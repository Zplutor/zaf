#include <zaf/internal/stream/byte_array_stream.h>
#include <zaf/internal/stream/byte_array_view_stream.h>

namespace zaf::internal {

ByteArrayStream::ByteArrayStream(StreamAccessMode access_mode) noexcept :
    MemoryStreamBase(access_mode) {

}


ByteArrayStream::ByteArrayStream(
    const void* data, 
    std::size_t size, 
    StreamAccessMode access_mode) 
    :
    MemoryStreamBase(access_mode),
    byte_array_(ByteArray::FromMemory(data, size)) {

}


ByteArrayStream::ByteArrayStream(std::size_t initial_size, StreamAccessMode access_mode) :
    MemoryStreamBase(access_mode) {

    byte_array_.Resize(initial_size);
}


HRESULT ByteArrayStream::GetUnderlyingBufferInfo(std::byte** pointer, std::size_t* size) noexcept {

    if (pointer) {
        *pointer = byte_array_.Data();
    }

    if (size) {
        *size = byte_array_.Size();
    }

    return S_OK;
}


HRESULT ByteArrayStream::ResizeUnderlyingBuffer(std::size_t new_size) noexcept {
    try {
        byte_array_.Resize(new_size);
        return S_OK;
    }
    catch (...) {
        return E_OUTOFMEMORY;
    }
}


HRESULT ByteArrayStream::CreateViewStream(
    std::unique_ptr<MemoryStreamBase>& view_stream) noexcept {

    try {
        auto this_stream = RetainCOMPtr(this);
        view_stream.reset(new ByteArrayViewStream{ std::move(this_stream) });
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