#include <zaf/internal/stream/byte_array_view_stream.h>

namespace zaf::internal {

ByteArrayViewStream::ByteArrayViewStream(COMPtr<ByteArrayStream> underlying_stream) noexcept :
    MemoryStreamBase(underlying_stream->AccessMode()),
    underlying_stream_(std::move(underlying_stream)) {

}


HRESULT ByteArrayViewStream::GetUnderlyingBufferInfo(
    std::byte** pointer, 
    std::size_t* size) noexcept {

    return underlying_stream_->GetUnderlyingBufferInfo(pointer, size);
}


HRESULT ByteArrayViewStream::ResizeUnderlyingBuffer(std::size_t new_size) noexcept {
    return underlying_stream_->ResizeUnderlyingBuffer(new_size);
}


HRESULT ByteArrayViewStream::CreateViewStream(
    std::unique_ptr<MemoryStreamBase>& view_stream) noexcept {

    try {
        view_stream.reset(new ByteArrayViewStream{ underlying_stream_ });
        return S_OK;
    }
    catch (const std::bad_alloc&) {
        return STG_E_INSUFFICIENTMEMORY;
    }
    catch (...) {
        return E_UNEXPECTED;
    }
}

}