#include <zaf/base/windows/com/stream/internal/external_memory_stream.h>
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

}
