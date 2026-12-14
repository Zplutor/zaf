#include <zaf/internal/stream/global_mem_stream.h>
#include <zaf/base/error/precondition_error.h>
#include <zaf/base/windows/win32_error.h>

namespace zaf::internal {

GlobalMemStream::GlobalMemStream(HGLOBAL handle, StreamAccessMode access_mode, bool is_adopted) :
    MemoryStreamBase(access_mode),
    global_mem_(handle),
    is_adopted_(is_adopted) {

    ZAF_EXPECT(global_mem_);
}


GlobalMemStream::~GlobalMemStream() {
    if (!is_adopted_) {
        auto abandoned = global_mem_.Detach();
    }
}


HRESULT GlobalMemStream::GetUnderlyingBufferInfo(std::byte** pointer, std::size_t* size) noexcept {

    try {
        if (!lock_) {
            lock_.emplace(global_mem_.Lock());
        }

        if (pointer) {
            *pointer = reinterpret_cast<std::byte*>(lock_->Pointer());
        }

        if (size) {
            *size = global_mem_.Size();
        }
        return S_OK;
    }
    catch (const Win32Error& error) {
        return HRESULT_FROM_WIN32(static_cast<DWORD>(error.code().value()));
    }
    catch (...) {
        return E_UNEXPECTED;
    }
}


HRESULT GlobalMemStream::ResizeUnderlyingBuffer(std::size_t new_size) noexcept {

    if (!CanWrite()) {
        return E_NOTIMPL;
    }

    try {
        if (lock_) {
            lock_.reset();
        }
        global_mem_.ReAlloc(new_size);
        return S_OK;
    }
    catch (const Win32Error& error) {
        return HRESULT_FROM_WIN32(static_cast<DWORD>(error.code().value()));
    }
    catch (...) {
        return E_UNEXPECTED;
    }
}


HRESULT GlobalMemStream::CreateViewStream(
    std::unique_ptr<MemoryStreamBase>& view_stream) noexcept {

    try {
        if (lock_) {
            lock_.reset();
        }

        if (is_adopted_) {

            auto mem_size = global_mem_.Size();
            auto cloned_mem = GlobalMem::Alloc(mem_size, GlobalMemFlags::Fixed);

            auto cloned_lock = cloned_mem.Lock();
            auto original_lock = global_mem_.Lock();
            std::memcpy(cloned_lock.Pointer(), original_lock.Pointer(), mem_size);

            view_stream.reset(new GlobalMemStream{ cloned_mem.Detach(), AccessMode(), true });
        }
        else {
            view_stream.reset(new GlobalMemStream{ global_mem_.Handle(), AccessMode(), false });
        }
        return S_OK;
    }
    catch (const std::bad_alloc&) {
        return STG_E_INSUFFICIENTMEMORY;
    }
    catch (const Win32Error& error) {
        return HRESULT_FROM_WIN32(static_cast<DWORD>(error.code().value()));
    }
    catch (...) {
        return E_UNEXPECTED;
    }
}

}
