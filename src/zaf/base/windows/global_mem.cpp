#include <zaf/base/windows/global_mem.h>
#include <strsafe.h>
#include <zaf/base/error/precondition_error.h>
#include <zaf/base/windows/win32_error.h>

namespace zaf {

template<typename POINTER_TYPE>
GlobalMemLock<POINTER_TYPE>::GlobalMemLock(HGLOBAL handle, POINTER_TYPE pointer) noexcept :
    handle_(handle),
    pointer_(pointer) {

}


template<typename POINTER_TYPE>
GlobalMemLock<POINTER_TYPE>::~GlobalMemLock() {
    Reset();
}


template<typename POINTER_TYPE>
GlobalMemLock<POINTER_TYPE>::GlobalMemLock(GlobalMemLock&& other) noexcept :
    handle_(other.handle_),
    pointer_(other.pointer_) {

    other.handle_ = nullptr;
    other.pointer_ = nullptr;
}


template<typename POINTER_TYPE>
GlobalMemLock<POINTER_TYPE>& GlobalMemLock<POINTER_TYPE>::operator=(
    GlobalMemLock&& other) noexcept {
    if (this != &other) {
        Reset();
        handle_ = other.handle_;
        pointer_ = other.pointer_;
        other.handle_ = nullptr;
        other.pointer_ = nullptr;
    }
    return *this;
}


template<typename POINTER_TYPE>
void GlobalMemLock<POINTER_TYPE>::Reset() noexcept {
    if (handle_) {
        GlobalUnlock(handle_);
        handle_ = nullptr;
        pointer_ = nullptr;
    }
}


template<typename POINTER_TYPE>
POINTER_TYPE GlobalMemLock<POINTER_TYPE>::Pointer() const noexcept {
    return pointer_;
}


template class GlobalMemLock<LPVOID>;
template class GlobalMemLock<LPCVOID>;


GlobalMem GlobalMem::Alloc(std::size_t size, GlobalMemFlags flags) {

    auto handle = GlobalAlloc(static_cast<UINT>(flags), size);
    if (!handle) {
        ZAF_THROW_WIN32_ERROR(GetLastError());
    }
    return GlobalMem{ handle };
}


GlobalMem GlobalMem::FromString(std::wstring_view string, GlobalMemFlags flags) {

    auto length_with_null = string.length() + 1;

    std::size_t memory_size = length_with_null * sizeof(wchar_t);
    auto memory = GlobalMem::Alloc(memory_size, flags);
    {
        auto lock = memory.Lock();
        StringCchCopy(
            reinterpret_cast<wchar_t*>(lock.Pointer()),
            length_with_null,
            string.data());
    }
    return memory;
}


GlobalMem::GlobalMem(HGLOBAL handle) : handle_(handle) {
    ZAF_EXPECT(handle_);
}


GlobalMem::~GlobalMem() {
    Reset();
}


GlobalMem::GlobalMem(GlobalMem&& other) noexcept : handle_(other.Detach()) {

}


GlobalMem& GlobalMem::operator=(GlobalMem&& other) noexcept {
    if (this != &other) {
        Reset(other.Detach());
    }
    return *this;
}


std::size_t GlobalMem::Size() const {

    //It's curious that GlobalSize won't set last error to zero for discarded memory.
    SetLastError(0);

    auto size = GlobalSize(handle_);
    //A discarded memory has zero size, which is not a failure.
    if (size == 0) {
        ZAF_THROW_IF_WIN32_ERROR(GetLastError());
    }
    return size;
}


void GlobalMem::ReAlloc(std::size_t new_size) {

    auto new_handle = GlobalReAlloc(handle_, new_size, GMEM_ZEROINIT);
    if (!new_handle) {
        ZAF_THROW_WIN32_ERROR(GetLastError());
    }

    handle_ = new_handle;
}


void GlobalMem::Reset(HGLOBAL new_handle) noexcept {
    if (handle_ != new_handle) {
        if (handle_) {
            GlobalFree(handle_);
        }
        handle_ = new_handle;
    }
}


HGLOBAL GlobalMem::Detach() noexcept {

    auto result = handle_;
    handle_ = nullptr;
    return result;
}


HGLOBAL GlobalMem::Handle() const noexcept {
    return handle_;
}



GlobalMem::operator bool() const noexcept {
    return !!handle_;
}


bool GlobalMem::IsDiscarded() const {
    
    UINT flags = GlobalFlags(handle_);
    if (flags == GMEM_INVALID_HANDLE) {
        ZAF_THROW_WIN32_ERROR(GetLastError());
    }
    return (flags & GMEM_DISCARDED) != 0;
}


GlobalMemLock<LPVOID> GlobalMem::Lock() {
    return GlobalMemLock<LPVOID>{ handle_, InnerLock() };
}


GlobalMemLock<LPCVOID> GlobalMem::Lock() const {
    return GlobalMemLock<LPCVOID>{ handle_, InnerLock() };
}


LPVOID GlobalMem::InnerLock() const {

    LPVOID pointer = GlobalLock(handle_);
    if (!pointer) {
        ZAF_THROW_WIN32_ERROR(GetLastError());
    }
    return pointer;
}


std::wstring GlobalMem::ToString() const {

    auto lock = Lock();
    return std::wstring{ reinterpret_cast<const wchar_t*>(lock.Pointer()) };
}

}
