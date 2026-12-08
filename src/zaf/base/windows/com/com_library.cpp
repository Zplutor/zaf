#include <zaf/base/windows/com/com_library.h>
#include <objbase.h>
#include <zaf/base/windows/com/com_error.h>

namespace zaf {

COMLibrary COMLibrary::Initialize() {
    HRESULT init_result = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    ZAF_THROW_IF_COM_ERROR(init_result);
    return COMLibrary{ init_result, false };
}


COMLibrary COMLibrary::InitializeForOLE() {
    HRESULT init_result = OleInitialize(nullptr);
    ZAF_THROW_IF_COM_ERROR(init_result);
    return COMLibrary{ init_result, true };
}


COMLibrary::COMLibrary(HRESULT init_result, bool is_for_ole) noexcept :
    init_result_(init_result),
    is_for_ole_(is_for_ole) {

}


COMLibrary::~COMLibrary() {
    UninitializeIfNeeded();
}


COMLibrary::COMLibrary(COMLibrary&& other) noexcept {
    MoveFromOther(std::move(other));
}


COMLibrary& COMLibrary::operator=(COMLibrary&& other) noexcept {
    if (this != &other) {
        UninitializeIfNeeded();
        MoveFromOther(std::move(other));
    }
    return *this;
}


void COMLibrary::MoveFromOther(COMLibrary&& other) noexcept {
    init_result_ = other.init_result_;
    is_for_ole_ = other.is_for_ole_;
    other.init_result_.reset();
}


void COMLibrary::UninitializeIfNeeded() noexcept {

    if (!init_result_ || !FAILED(*init_result_)) {
        return;
    }

    if (is_for_ole_) {
        OleUninitialize();
    }
    else {
        CoUninitialize();
    }
}

}