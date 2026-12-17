#include <zaf/base/windows/global_mem.h>
#include <strsafe.h>
#include <zaf/base/error/invalid_data_error.h>
#include <zaf/base/error/precondition_error.h>
#include <zaf/base/windows/win32_error.h>

namespace zaf {
namespace {

GlobalMem AllocGlobalMem(std::size_t size, bool is_fixed, GlobalMemFlags flags) {

    UINT system_flags = is_fixed ? GMEM_FIXED : GMEM_MOVEABLE;
    if (!HasFlag(flags, GlobalMemFlags::NoZeroInit)) {
        system_flags |= GMEM_ZEROINIT;
    }
    auto handle = GlobalAlloc(system_flags, size);
    if (!handle) {
        ZAF_THROW_WIN32_ERROR(GetLastError());
    }
    return GlobalMem{ handle };
}


GlobalMem AllocGlobalMemFromString(std::wstring_view string, bool is_fixed) {

    auto length_with_null = string.length() + 1;
    std::size_t memory_size = length_with_null * sizeof(wchar_t);
    auto memory = AllocGlobalMem(memory_size, is_fixed, GlobalMemFlags::None);
    {
        auto lock = memory.Lock();
        StringCchCopyN(
            reinterpret_cast<wchar_t*>(lock.Pointer()),
            length_with_null,
            string.data(),
            string.length());
    }
    return memory;
}

} // namespace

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


GlobalMem GlobalMem::AllocFixed(std::size_t size, GlobalMemFlags flags) {
    return AllocGlobalMem(size, true, flags);
}


GlobalMem GlobalMem::AllocMovable(std::size_t size, GlobalMemFlags flags) {
    return AllocGlobalMem(size, false, flags);
}


GlobalMem GlobalMem::AllocFixedFromString(std::wstring_view string) {
    return AllocGlobalMemFromString(string, true);
}


GlobalMem GlobalMem::AllocMovableFromString(std::wstring_view string) {
    return AllocGlobalMemFromString(string, false);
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

    ZAF_EXPECT(handle_);

    //It's curious that GlobalSize won't set last error to zero for discarded memory.
    SetLastError(0);

    auto size = GlobalSize(handle_);
    //A discarded memory has zero size, which is not a failure.
    if (size == 0) {
        ZAF_THROW_IF_WIN32_ERROR(GetLastError());
    }
    return size;
}


void GlobalMem::ReAlloc(std::size_t new_size, GlobalMemFlags flags) {

    ZAF_EXPECT(handle_);

    UINT system_flags{};
    if (!HasFlag(flags, GlobalMemFlags::NoZeroInit)) {
        system_flags |= GMEM_ZEROINIT;
    }

    auto new_handle = GlobalReAlloc(handle_, new_size, system_flags);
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

    ZAF_EXPECT(handle_);

    UINT flags = GlobalFlags(handle_);
    if (flags == GMEM_INVALID_HANDLE) {
        ZAF_THROW_WIN32_ERROR(GetLastError());
    }
    return (flags & GMEM_DISCARDED) != 0;
}


GlobalMemLock<LPVOID> GlobalMem::Lock() {

    ZAF_EXPECT(handle_);
    return GlobalMemLock<LPVOID>{ handle_, InnerLock() };
}


GlobalMemLock<LPCVOID> GlobalMem::Lock() const {

    ZAF_EXPECT(handle_);
    return GlobalMemLock<LPCVOID>{ handle_, InnerLock() };
}


LPVOID GlobalMem::InnerLock() const {

    LPVOID pointer = GlobalLock(handle_);
    if (!pointer) {
        ZAF_THROW_WIN32_ERROR(GetLastError());
    }
    return pointer;
}


std::wstring GlobalMem::InterpretAsString() const {

    ZAF_EXPECT(handle_);

    // Lock the memory first, so that a discarded memory can be detected and a corresponding error
    // can be thrown before other errors.
    auto lock = Lock();

    // If the memory size is less than the size of a wchar_t, it cannot be a valid string.
    auto memory_size = this->Size();
    if (memory_size < sizeof(wchar_t)) {
        throw InvalidDataError(ZAF_SOURCE_LOCATION());
    }

    // If the memory size is not a multiple of the size of a wchar_t, it should be considered as
    // an invalid string. But we still need to try to interpret it as a string, in case the 
    // null-terminator is present before the last byte.
    // In this case, we will use the memory size rounded down.
    auto char_count_with_null = memory_size / sizeof(wchar_t);
    auto char_buffer = reinterpret_cast<const wchar_t*>(lock.Pointer());

    std::size_t actual_char_count{};
    HRESULT hresult = StringCchLength(char_buffer, char_count_with_null, &actual_char_count);

    // If the string is not null-terminated, StringCchLength will return a failure code. In this 
    // case, we consider it as invalid data.
    if (FAILED(hresult)) {
        throw InvalidDataError(ZAF_SOURCE_LOCATION());
    }

    // +1 for the null terminator, as StringCchCopyN will write the null terminator to the 
    // destination buffer, though the std::wstring may already reserve an extra char for the 
    // null terminator.
    auto buffer_size = actual_char_count + 1; 
    std::wstring result(buffer_size, 0);

    StringCchCopyN(result.data(), buffer_size, char_buffer, actual_char_count);

    // Remove the null terminator.
    result.resize(actual_char_count); 
    return result;
}

}
