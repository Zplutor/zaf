#include <zaf/application.h>
#include <mutex>
#include <atlbase.h>
#include <dwrite.h>
#include <set>
#include <zaf/application_delegate.h>
#include <zaf/base/windows/com/com_error.h>
#include <zaf/base/windows/com/com_library.h>
#include <zaf/base/error/precondition_error.h>
#include <zaf/config.h>
#include <zaf/crypto/internal/crypto_manager.h>
#include <zaf/graphic/d2d/direct2d_factory.h>
#include <zaf/graphic/dwrite/direct_write_factory.h>
#include <zaf/graphic/wic/imaging_factory.h>
#include <zaf/internal/message_loop.h>
#include <zaf/internal/system_message_window.h>
#include <zaf/resource/resource_factory.h>
#include <zaf/rx/internal/rx_runtime.h>
#include <zaf/rx/subject/single_subject.h>
#include <zaf/rx/subject/subject.h>
#include <zaf/window/screen_manager.h>
#include <zaf/window/window.h>
#include <zaf/window/window_class_registry.h>
#include <zaf/window/window_holder.h>

namespace zaf::internal {

/**
Essential components that need to be initialized in Application::Initialize().

When to use std::optional:
- The constructor is public so that std::optional::emplace() is available.
- The object is movable, so that essentials can be reset when exception is thrown during 
  initialization.
*/
class ApplicationEssentials : NonCopyable {
public:
    ApplicationEssentials() noexcept = default;
    ~ApplicationEssentials() = default;

    ApplicationEssentials(ApplicationEssentials&&) noexcept = default;
    ApplicationEssentials& operator=(ApplicationEssentials&&) noexcept = default;

public:
    // The COM library must be placed at the first position, so that it is destroyed at the last
    // position.
    std::optional<COMLibrary> com_library;
    std::optional<d2d::Direct2DFactory> direct2d_factory;
    std::optional<dwrite::DirectWriteFactory> directwrite_factory;
    std::optional<wic::ImagingFactory> imaging_factory;
    std::unique_ptr<rx::internal::RxRuntime> rx_runtime;
    std::unique_ptr<ResourceFactory> resource_factory;
    std::unique_ptr<WindowClassRegistry> window_class_registry;
    std::unique_ptr<internal::SystemMessageWindow> system_message_window;
    std::unique_ptr<ScreenManager> screen_manager;
};


class ApplicationPrivate : NonCopyableNonMovable {
public:
    ApplicationPrivate() noexcept = default;
    ~ApplicationPrivate() = default;

    void Initialize(const InitializationOptions& parameters, rx::DisposeBag& dispose_bag) {

        ZAF_EXPECT(!this->is_initialized);

        try {
            InitializeEssentials(parameters, dispose_bag);
            this->delegate = parameters.delegate;
            this->is_initialized = true;
        }
        catch (...) {
            // Reset essentials to release all resources that have been initialized.
            this->essentials = ApplicationEssentials{};
            throw;
        }
    }

    void RaiseStartedEvent() {

        ApplicationStartedInfo event_info;
        auto event_observer = this->started_event.AsObserver();
        event_observer.OnSuccess(event_info);

        if (this->delegate) {
            this->delegate->OnApplicationStarted(event_info);
        }
    }

    void RaiseExitingEvent() {

        ApplicationExitingInfo event_info;
        auto event_observer = this->exiting_event.AsObserver();
        event_observer.OnSuccess(event_info);

        if (this->delegate) {
            this->delegate->OnApplicationExiting(event_info);
        }
    }

    void DestroyAllWindows() {

        //Copy is needed because windows_ will be modified during closing windows.
        auto all_holders = this->window_holders;
        for (const auto& each_holder : all_holders) {

            const auto& window = each_holder->Window();
            if (window) {
                window->Destroy();
            }
        }
    }

public:
    bool is_initialized{};

    ApplicationEssentials essentials;

    std::weak_ptr<Window> main_window;
    std::set<std::shared_ptr<WindowHolder>> window_holders;

    std::unique_ptr<crypto::internal::CryptoManager> crypto_manager;
    std::once_flag crypto_manager_once_flag;

    std::shared_ptr<ApplicationDelegate> delegate;

    rx::SingleSubject<ApplicationStartedInfo> started_event;
    rx::SingleSubject<ApplicationExitingInfo> exiting_event;
    rx::Subject<SystemTaskbarCreatedInfo> system_taskbar_created_event;
    rx::Subject<SystemTimeChangedInfo> system_time_changed_event;
    rx::SingleSubject<SystemSessionEndingInfo> system_session_ending_event;

private:
    void InitializeEssentials(
        const InitializationOptions& parameters, 
        rx::DisposeBag& dispose_bag) {

        essentials.com_library = COMLibrary::InitializeForOLE();
        InitializeDirect2DFactory();
        InitializeDirectWriteFactory();
        InitializeImagingFactory();

        essentials.rx_runtime.reset(new rx::internal::RxRuntime{});

        essentials.resource_factory.reset(new ResourceFactory{ parameters.custom_uri_loader });

        essentials.window_class_registry.reset(new WindowClassRegistry{
            parameters.window_icon,
            parameters.window_small_icon 
        });

        essentials.screen_manager.reset(new ScreenManager{});

        InitializeSystemMessageWindow(dispose_bag);
    }


    void InitializeDirect2DFactory() {

        COMPtr<ID2D1Factory> ptr;
        HRESULT hresult = D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, ptr.Reset());

        ZAF_THROW_IF_COM_ERROR(hresult);
        essentials.direct2d_factory = d2d::Direct2DFactory::FromPtr(std::move(ptr));
    }


    void InitializeDirectWriteFactory() {

        COMPtr<IDWriteFactory> ptr;
        HRESULT hresult = DWriteCreateFactory(
            DWRITE_FACTORY_TYPE_SHARED,
            __uuidof(IDWriteFactory),
            reinterpret_cast<IUnknown**>(ptr.Reset()));

        ZAF_THROW_IF_COM_ERROR(hresult);
        essentials.directwrite_factory = dwrite::DirectWriteFactory::FromPtr(std::move(ptr));
    }


    void InitializeImagingFactory() {

        COMPtr<IWICImagingFactory> ptr;
        HRESULT hresult = CoCreateInstance(
            CLSID_WICImagingFactory,
            nullptr,
            CLSCTX_INPROC_SERVER,
            __uuidof(IWICImagingFactory),
            reinterpret_cast<void**>(ptr.Reset()));

        ZAF_THROW_IF_COM_ERROR(hresult);
        essentials.imaging_factory = wic::ImagingFactory::FromPtr(std::move(ptr));
    }


    void InitializeSystemMessageWindow(rx::DisposeBag& dispose_bag) {

        essentials.system_message_window.reset(new internal::SystemMessageWindow{});

        auto task_bar_created_message_id = RegisterWindowMessage(L"TaskbarCreated");

        dispose_bag += essentials.system_message_window->MessageReceivedEvent().Subscribe(
            [this, task_bar_created_message_id](const Message& message) {

                if (message.ID() == task_bar_created_message_id) {
                    auto event_observer = this->system_taskbar_created_event.AsObserver();
                    event_observer.OnNext(SystemTaskbarCreatedInfo{});
                    if (this->delegate) {
                        this->delegate->OnSystemTaskbarCreated(SystemTaskbarCreatedInfo{});
                    }
                }
                else if (message.ID() == WM_TIMECHANGE) {
                    auto event_observer = this->system_time_changed_event.AsObserver();
                    event_observer.OnNext(SystemTimeChangedInfo{});
                    if (this->delegate) {
                        this->delegate->OnSystemTimeChanged(SystemTimeChangedInfo{});
                    }
                }
                else if (message.ID() == WM_ENDSESSION) {
                    auto event_observer = this->system_session_ending_event.AsObserver();
                    event_observer.OnSuccess(SystemSessionEndingInfo{});
                    if (this->delegate) {
                        this->delegate->OnSystemSessionEnding(SystemSessionEndingInfo{});
                    }
                }
            });
    }
};

} // zaf::internal

namespace zaf {

Application& Application::Instance() {
    static Application instance;
    return instance;
}


Application::Application() : private_(std::make_unique<internal::ApplicationPrivate>()) {

}


Application::~Application() {

    //Make sure that all windows are destroyed before exiting application.
    assert(private_->window_holders.empty());
}


void Application::Initialize(const InitializationOptions& parameters) {
    private_->Initialize(parameters, Disposables());
}


void Application::Run() {

    ZAF_EXPECT(private_->is_initialized);

    private_->RaiseStartedEvent();

    internal::MessageLoop message_loop;
    message_loop.Run();

    private_->window_holders.clear();

    private_->RaiseExitingEvent();
}


void Application::Exit() {

    private_->DestroyAllWindows();
    PostQuitMessage(0);
}


std::filesystem::path Application::GetWorkingDirectoryPath() const {

    wchar_t buffer[MAX_PATH]{};
    GetCurrentDirectory(MAX_PATH, buffer);

    return std::filesystem::path{ buffer };
}


std::filesystem::path Application::GetExeFilePath() const {

    wchar_t buffer[MAX_PATH]{};
    GetModuleFileName(nullptr, buffer, MAX_PATH);
    return buffer;
}


std::filesystem::path Application::GetExeDirectoryPath() const {
    return GetExeFilePath().parent_path();
}


float Application::GetSystemDPI() const {
    return static_cast<float>(GetDpiForSystem());
}


const std::shared_ptr<ApplicationDelegate>& Application::Delegate() const noexcept {
    return private_->delegate;
}


ResourceFactory& Application::GetResourceFactory() const {
    return *private_->essentials.resource_factory;
}


d2d::Direct2DFactory& Application::Direct2DFactory() const noexcept {
    return *private_->essentials.direct2d_factory;
}


dwrite::DirectWriteFactory& Application::DirectWriteFactory() const noexcept {
    return *private_->essentials.directwrite_factory;
}


wic::ImagingFactory& Application::ImagingFactory() const noexcept {
    return *private_->essentials.imaging_factory;
}


WindowClassRegistry& Application::GetWindowClassRegistry() const {
    return *private_->essentials.window_class_registry;
}


ScreenManager& Application::GetScreenManager() const noexcept {
    return *private_->essentials.screen_manager;
}


std::shared_ptr<Window> Application::MainWindow() const noexcept {
    return private_->main_window.lock();
}


rx::internal::RxRuntime& Application::GetRxRuntime() const {
    return *private_->essentials.rx_runtime;
}


rx::Single<ApplicationStartedInfo> Application::StartedEvent() const noexcept {
    return private_->started_event.AsSingle();
}


rx::Single<ApplicationExitingInfo> Application::ExitingEvent() const noexcept {
    return private_->exiting_event.AsSingle();
}


rx::Observable<SystemTaskbarCreatedInfo> Application::SystemTaskbarCreatedEvent() const noexcept {
    return private_->system_taskbar_created_event.AsObservable();
}


rx::Observable<SystemTimeChangedInfo> Application::SystemTimeChangedEvent() const noexcept {
    return private_->system_time_changed_event.AsObservable();
}


rx::Single<SystemSessionEndingInfo> Application::SystemSessionEndingEvent() const noexcept {
    return private_->system_session_ending_event.AsSingle();
}


void Application::RegisterShownWindow(const std::shared_ptr<WindowHolder>& window_holder) {

    ZAF_EXPECT(window_holder->Window());

    private_->window_holders.insert(window_holder);
}


void Application::UnregisterShownWindow(const std::shared_ptr<WindowHolder>& window_holder) {

    private_->window_holders.erase(window_holder);

    auto main_window = private_->main_window.lock();
    if (main_window == window_holder->Window()) {
        Exit();
    }
}


bool Application::IsWindowRegistered(const std::shared_ptr<Window>& window) const noexcept {

    for (const auto& each_holder : private_->window_holders) {
        if (each_holder->Window() == window) {
            return true;
        }
    }
    return false;
}


void Application::SetMainWindow(std::shared_ptr<Window> window) noexcept {
    private_->main_window = std::move(window);
}


crypto::internal::CryptoManager& Application::CryptoManager() {

    std::call_once(private_->crypto_manager_once_flag, [this]() {
        private_->crypto_manager = std::make_unique<crypto::internal::CryptoManager>();
    });
    return *private_->crypto_manager;
}

}