#include <zaf/base/windows/com/stream/internal/memory_stream_base.h>
#include <zaf/base/windows/com/stream/internal/memory_stream_view.h>

namespace zaf::internal {

MemoryStreamBase::MemoryStreamBase(StreamAccessMode access_mode) noexcept :
    access_mode_(access_mode) {

}


HRESULT STDMETHODCALLTYPE MemoryStreamBase::QueryInterface(REFIID iid, void** object) {

    if (!object) {
        return E_INVALIDARG;
    }

    if (iid == IID_IUnknown ||
        iid == IID_ISequentialStream ||
        iid == IID_IStream ||
        iid == IID_IMemoryStream) {

        *object = this;
        AddRef();
        return S_OK;
    }

    *object = nullptr;
    return E_NOINTERFACE;
}


ULONG STDMETHODCALLTYPE MemoryStreamBase::AddRef() {
    return InterlockedIncrement(&reference_count_);
}


ULONG STDMETHODCALLTYPE MemoryStreamBase::Release() {
    LONG new_reference_count = InterlockedDecrement(&reference_count_);
    if (new_reference_count == 0) {
        delete this;
    }
    return new_reference_count;
}


HRESULT STDMETHODCALLTYPE MemoryStreamBase::Read(
    void* buffer,
    ULONG expected_read_size,
    ULONG* actual_read_size) {

    if (!buffer) {
        return STG_E_INVALIDPOINTER;
    }

    if (!CanRead()) {
        return STG_E_ACCESSDENIED;
    }

    std::byte* pointer{};
    std::size_t size{};
    HRESULT hresult = GetUnderlyingBufferInfo(&pointer, &size);
    if (FAILED(hresult)) {
        return hresult;
    }

    auto read_size =
        (std::min)(static_cast<std::size_t>(expected_read_size), size - seek_position_);

    std::memcpy(buffer, pointer + seek_position_, read_size);
    seek_position_ += read_size;

    if (actual_read_size) {
        *actual_read_size = static_cast<ULONG>(read_size);
    }
    return S_OK;
}


HRESULT STDMETHODCALLTYPE MemoryStreamBase::Write(const void* pv, ULONG cb, ULONG* written_size) {

    if (!pv) {
        return STG_E_INVALIDPOINTER;
    }

    if (!CanWrite()) {
        return STG_E_ACCESSDENIED;
    }

    std::byte* pointer{};
    std::size_t size{};
    HRESULT hresult = GetUnderlyingBufferInfo(&pointer, &size);
    if (FAILED(hresult)) {
        return hresult;
    }

    ULONG write_size = cb;

    std::size_t new_size = seek_position_ + write_size;
    if (size < new_size) {
        HRESULT resize_result = ResizeUnderlyingBuffer(new_size);
        if (FAILED(resize_result)) {
            write_size = static_cast<ULONG>(size - seek_position_);
            if (write_size == 0) {
                return STG_E_MEDIUMFULL;
            }
        }
        else {
            hresult = GetUnderlyingBufferInfo(&pointer, nullptr);
            if (FAILED(hresult)) {
                return hresult;
            }
        }
    }

    std::memcpy(pointer + seek_position_, pv, write_size);
    seek_position_ += write_size;

    if (written_size) {
        *written_size = write_size;
    }
    return S_OK;
}


HRESULT STDMETHODCALLTYPE MemoryStreamBase::Seek(
    LARGE_INTEGER offset, 
    DWORD origin, 
    ULARGE_INTEGER* new_position) {

    std::size_t size{};
    HRESULT hresult = GetUnderlyingBufferInfo(nullptr, &size);
    if (FAILED(hresult)) {
        return hresult;
    }

    std::int64_t new_seek_position{};
    if (origin == STREAM_SEEK_SET) {
        new_seek_position = offset.QuadPart;
    }
    else if (origin == STREAM_SEEK_CUR) {
        new_seek_position = seek_position_ + offset.QuadPart;
    }
    else if (origin == STREAM_SEEK_END) {
        new_seek_position = static_cast<std::int64_t>(size) + offset.QuadPart;
    }
    else {
        return E_INVALIDARG;
    }

    if (new_seek_position < 0) {
        return E_INVALIDARG;
    }

    if (new_seek_position > static_cast<std::int64_t>(size)) {
        new_seek_position = size;
    }

    seek_position_ = new_seek_position;

    if (new_position) {
        new_position->QuadPart = new_seek_position;
    }
    return S_OK;
}


HRESULT STDMETHODCALLTYPE MemoryStreamBase::SetSize(ULARGE_INTEGER libNewSize) {
    return ResizeUnderlyingBuffer(libNewSize.QuadPart);
}


HRESULT STDMETHODCALLTYPE MemoryStreamBase::CopyTo(
    IStream* other_stream,
    ULARGE_INTEGER size, 
    ULARGE_INTEGER* actual_read_size,
    ULARGE_INTEGER* actual_write_size) {
    
    if (!other_stream) {
        return STG_E_INVALIDPOINTER;
    }

    if (static_cast<IStream*>(this) == other_stream) {
        if (actual_read_size) {
            *actual_read_size = size;
        }
        if (actual_write_size) {
            *actual_write_size = size;
        }
        return S_OK;
    }

    std::byte* read_pointer{};
    std::size_t read_size{};
    HRESULT hresult = GetUnderlyingBufferInfo(&read_pointer, &read_size);
    if (FAILED(hresult)) {
        return hresult;
    }

    ULONG write_size{};
    hresult = other_stream->Write(
        read_pointer,
        static_cast<ULONG>(read_size),
        &write_size);

    if (FAILED(hresult)) {
        return hresult;
    }

    if (actual_read_size) {
        actual_read_size->QuadPart = read_size;
    }
    if (actual_write_size) {
        actual_write_size->QuadPart = write_size;
    }
    return S_OK;
}


HRESULT STDMETHODCALLTYPE MemoryStreamBase::Commit(DWORD grfCommitFlags) {
    return S_OK;
}


HRESULT STDMETHODCALLTYPE MemoryStreamBase::Revert(void) {
    return S_OK;
}


HRESULT STDMETHODCALLTYPE MemoryStreamBase::LockRegion(
    ULARGE_INTEGER libOffset,
    ULARGE_INTEGER cb, 
    DWORD dwLockType) {

    return E_NOTIMPL;
}


HRESULT STDMETHODCALLTYPE MemoryStreamBase::UnlockRegion(
    ULARGE_INTEGER libOffset, 
    ULARGE_INTEGER cb,
    DWORD dwLockType) {

    return E_NOTIMPL;
}


HRESULT STDMETHODCALLTYPE MemoryStreamBase::Stat(STATSTG* state, DWORD grfStatFlag) {

    if (!state) {
        return STG_E_INVALIDPOINTER;
    }

    std::size_t size{};
    HRESULT hresult = GetUnderlyingBufferInfo(nullptr, &size);
    if (FAILED(hresult)) {
        return hresult;
    }

    state->pwcsName = nullptr;
    state->type = STGTY_LOCKBYTES;
    state->cbSize.QuadPart = size;
    state->mtime.dwLowDateTime = 0;
    state->mtime.dwHighDateTime = 0;
    state->ctime.dwLowDateTime = 0;
    state->ctime.dwHighDateTime = 0;
    state->atime.dwLowDateTime = 0;
    state->atime.dwHighDateTime = 0;
    state->grfMode = static_cast<DWORD>(access_mode_);
    state->grfLocksSupported = 0;
    state->clsid = CLSID_NULL;
    state->grfStateBits = 0;
    state->reserved = 0;
    return S_OK;
}


HRESULT STDMETHODCALLTYPE MemoryStreamBase::Clone(IStream** new_stream) {

    if (!new_stream) {
        return STG_E_INVALIDPOINTER;
    }

    std::unique_ptr<MemoryStreamBase> view_stream;
    HRESULT hresult = CreateViewStream(view_stream);
    if (FAILED(hresult)) {
        return hresult;
    }

    view_stream->seek_position_ = seek_position_;
    *new_stream = view_stream.release();
    return S_OK;
}


HRESULT STDMETHODCALLTYPE MemoryStreamBase::GetBuffer(LPCVOID* buffer) {

    if (!buffer) {
        return STG_E_INVALIDPOINTER;
    }

    std::byte* pointer{};
    HRESULT hresult = GetUnderlyingBufferInfo(&pointer, nullptr);
    if (FAILED(hresult)) {
        return hresult;
    }

    *buffer = pointer;
    return S_OK;
}


HRESULT MemoryStreamBase::CreateViewStream(
    std::unique_ptr<MemoryStreamBase>& view_stream) noexcept {

    try {
        view_stream.reset(new MemoryStreamView{ RetainCOMPtr(this) });
        return S_OK;
    }
    catch (const std::bad_alloc&) {
        return STG_E_INSUFFICIENTMEMORY;
    }
    catch (...) {
        return E_UNEXPECTED;
    }
}


StreamAccessMode MemoryStreamBase::AccessMode() const noexcept {
    return access_mode_;
}


bool MemoryStreamBase::CanRead() const noexcept {
    return
        (access_mode_ == StreamAccessMode::Read) ||
        (access_mode_ == StreamAccessMode::ReadWrite);
}


bool MemoryStreamBase::CanWrite() const noexcept {
    return
        (access_mode_ == StreamAccessMode::Write) ||
        (access_mode_ == StreamAccessMode::ReadWrite);
}

}