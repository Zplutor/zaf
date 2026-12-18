#include <zaf/base/windows/com/stream/internal/memory_stream_view.h>

namespace zaf::internal {

MemoryStreamView::MemoryStreamView(COMPtr<MemoryStreamBase> underlying_stream) noexcept :
    MemoryStreamBase(underlying_stream->AccessMode()),
    underlying_stream_(std::move(underlying_stream)) {

}


HRESULT MemoryStreamView::GetUnderlyingBufferInfo(
    std::byte** pointer, 
    std::size_t* size) noexcept {

    return underlying_stream_->GetUnderlyingBufferInfo(pointer, size);
}


HRESULT MemoryStreamView::ResizeUnderlyingBuffer(std::size_t new_size) noexcept {
    return underlying_stream_->ResizeUnderlyingBuffer(new_size);
}


HRESULT MemoryStreamView::CreateViewStream(
    std::unique_ptr<MemoryStreamBase>& view_stream) noexcept {

    try {
        view_stream.reset(new MemoryStreamView{ underlying_stream_ });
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
