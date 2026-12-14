#include <zaf/internal/stream/external_memory_stream.h>
#include <zaf/base/error/precondition_error.h>

namespace zaf::internal {

ExternalMemoryStream::ExternalMemoryStream(
    const void* memory,
    std::size_t size,
    StreamAccessMode access_mode)
    :
    MemoryStreamBase(access_mode),
    memory_(reinterpret_cast<std::byte*>(const_cast<void*>(memory))),
    size_(size) {

    ZAF_EXPECT(memory);
}


HRESULT ExternalMemoryStream::GetUnderlyingBufferInfo(
    std::byte** pointer,
    std::size_t* size) noexcept {

    if (pointer) {
        *pointer = memory_;
    }

    if (size) {
        *size = size_;
    }

    return S_OK;
}


HRESULT ExternalMemoryStream::ResizeUnderlyingBuffer(std::size_t new_size) noexcept {
    return E_NOTIMPL;
}


HRESULT ExternalMemoryStream::CreateViewStream(
    std::unique_ptr<MemoryStreamBase>& view_stream) noexcept {

    try {
        view_stream.reset(new ExternalMemoryStream{ memory_, size_, AccessMode() });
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
