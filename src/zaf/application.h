#pragma once

#include <Windows.h>
#include <filesystem>
#include <memory>
#include <zaf/application_event_infos.h>
#include <zaf/rx/disposable_host.h>
#include <zaf/rx/observable.h>
#include <zaf/rx/single.h>

namespace zaf::rx::internal {
class RxRuntime;
}

namespace zaf::internal {
class ApplicationPrivate;
class WindowLifecycleFacet;
class WindowVisibilityFacet;
}

namespace zaf::testing {
class WindowTest;
}

namespace zaf::d2d {
class Direct2DFactory;
}

namespace zaf::dwrite {
class DirectWriteFactory;
}

namespace zaf::wic {
class ImagingFactory;
}

namespace zaf {
namespace crypto::internal {
class CryptoManager;
}

class ApplicationDelegate;
class ResourceFactory;
class ScreenManager;
class URILoader;
class Window;
class WindowClassRegistry;
class WindowHolder;

class InitializationOptions {
public:
    std::shared_ptr<ApplicationDelegate> delegate;
    HICON window_icon{};
    HICON window_small_icon{};
    std::shared_ptr<URILoader> custom_uri_loader;
};

/**
A singleton class representing the zaf runtime, which manages the application's lifecycle, and 
provides access global shared objects and resources.

@details 
    Before using any facilities of zaf, users must call Initialize() to initialize the runtime. 
    Typically, this is done at the entry point of the application. 

    Users can implement the ApplicationDelegate interface and pass the object into the runtime via 
    Initialize(). The interface methods will be called at certain times during the application's 
    lifecycle. Such as when the application begins to run and is about to end.

    After initialization, users can call Run() to start the application running. Users are 
    responsible for creating and showing windows. This can be done either in the
    ApplicationDelegate::OnApplicationStarted() or by subscribing to the StartedEvent().

    A window can be set as the main window of the application by calling SetMainWindow(). Once the 
    main window is destroyed, the application ends automatically. Users also can call Exit()
    to end the application manually.
*/
class Application : public rx::DisposableHost, NonCopyableNonMovable {
public:
    /**
    Gets the singleton instance.
    */
    static Application& Instance();

public:
    /**
    Initializes the application runtime.

    @param options
        The initialization options.

    @pre 
        The application runtime hasn't been initialized.

    @throw zaf::PreconditionError
        Thrown if the precondition is violated.

    @throw zaf::COMError
        Thrown if there are errors during initialization.

    @details
        This method should be called to initialize the runtime at the entry point of the 
        application, before using any facilities of zaf.

        If initialization fails, the application can not continue to run and should exit.
    */
    void Initialize(const InitializationOptions& options);

    /**
    Runs the application by entering a main message loop.

    @pre 
        The application runtime has been initialized.

    @throw PreconditionError
        Thrown if the precondition is violated.

    @throw ...
        Any exceptions that are thrown by:
        - ApplicationDelegate::OnApplicationStarted() or subscriptions of StartedEvent();
        - User codes during the handling of the main message loop.
        - ApplicationDelegate::OnApplicationExiting() or subscriptions of ExitingEvent();

    @details
        This method will not return until the message loop ends.

        Before the message loop starts, ApplicationDelegate::OnApplicationStarted() is called, and then
        StartedEvent() is raised. After the message loop ends, ApplicationDelegate::OnApplicationExiting() is 
        called, and then ExitingEvent() is raised.

        To end the main message loop, users can either close the main window or call Exit().
     */
    void Run();

    /**
    Exits the application.

    @details
        This method destroys all windows and ends the main message loop.
    */
    void Exit();

    /**
    Gets the ApplicationDelegate object that is passed into the application runtime when calling 
    Initialize().

    @return
        The ApplicationDelegate object. It might be nullptr if no such object is set when calling 
        Initialize().
    */
    const std::shared_ptr<ApplicationDelegate>& Delegate() const noexcept;

    std::filesystem::path GetWorkingDirectoryPath() const;
    std::filesystem::path GetExeFilePath() const;
    std::filesystem::path GetExeDirectoryPath() const;

    ResourceFactory& GetResourceFactory() const;
    d2d::Direct2DFactory& Direct2DFactory() const noexcept;
    dwrite::DirectWriteFactory& DirectWriteFactory() const noexcept;
    wic::ImagingFactory& ImagingFactory() const noexcept;
    WindowClassRegistry& GetWindowClassRegistry() const;
    ScreenManager& GetScreenManager() const noexcept;

    /**
     Get the system DPI.
     */
    float GetSystemDPI() const;

    /**
    Gets the event that is raised after the application has started running.

    @details
        Users can perform startup tasks at this event, such as creating and showing the main
        window.

        This event should be subscribed before calling Run().

        This event is raised before calling ApplicationDelegate::OnApplicationStarted().
    */
    rx::Single<ApplicationStartedInfo> StartedEvent() const noexcept;

    /**
    Gets the event that is raised when the application is about to exit.

    @details
        Users can perform cleanup tasks at this event.

        This event is raised before calling ApplicationDelegate::OnApplicationExiting().
    */
    rx::Single<ApplicationExitingInfo> ExitingEvent() const noexcept;

    /**
    Gets the event that is raised when the system taskbar is created.

    @details
        This event is raised when the application receives the system-wide "TaskbarCreated" 
        message, which is sent by the system when the taskbar is created or recreated.

        This event is raised before calling ApplicationDelegate::OnSystemTaskbarCreated().
    */
    rx::Observable<SystemTaskbarCreatedInfo> SystemTaskbarCreatedEvent() const noexcept;

    /**
    Gets the event that is raised when the system time is changed.

    Details
        This event is raised when the application receives a `WM_TIMECHANGE` message.

        This event is raised before calling ApplicationDelegate::OnSystemTimeChanged().
    */
    rx::Observable<SystemTimeChangedInfo> SystemTimeChangedEvent() const noexcept;

    /**
    Gets the event that is raised when the system user session is about to end.

    @details
        This event is raised before calling ApplicationDelegate::OnSystemSessionEnding().
    */
    rx::Single<SystemSessionEndingInfo> SystemSessionEndingEvent() const noexcept;

    /**
    Gets the main window of the application.

    @return
        The main window of the application. It might be nullptr if no main window is set.
    */
    std::shared_ptr<Window> MainWindow() const noexcept;

    /**
    Sets the main window for the application.

    @param window
        The window to set. It can be nullptr to cancel setting the main window. Despite this
        parameter being defined as std::shared_ptr, the application won't share ownership of the 
        window; users must manage the window's lifecycle themselves.

    @details
        The application will terminate automatically after the main window is destroyed.
    */
    void SetMainWindow(std::shared_ptr<Window> window) noexcept;
    
private:
    friend class Window;
    friend class internal::WindowLifecycleFacet;
    friend class internal::WindowVisibilityFacet;
    friend class zaf::testing::WindowTest;

    void RegisterShownWindow(const std::shared_ptr<WindowHolder>& window_holder);
    void UnregisterShownWindow(const std::shared_ptr<WindowHolder>& window_holder);
    bool IsWindowRegistered(const std::shared_ptr<Window>& window) const noexcept;

private:
    friend class rx::internal::RxRuntime;
    rx::internal::RxRuntime& GetRxRuntime() const;

    friend class crypto::internal::CryptoManager;
    crypto::internal::CryptoManager& CryptoManager();

private:
    Application();
    ~Application();

private:
    std::unique_ptr<internal::ApplicationPrivate> private_;
};


/**
Gets the singleton instance of the application.

@return
    The singleton instance of the application.

@throw std::bad_alloc
    Thrown if failed to allocate memory for the singleton instance.

@details
    This function is a convenient way to get the singleton instance of the application, which is 
    equivalent to calling `zaf::Application::Instance()`.
*/
inline Application& App() {
    return Application::Instance();
}

}