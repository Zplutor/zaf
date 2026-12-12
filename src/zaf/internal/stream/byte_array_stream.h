#pragma once

#include <zaf/base/byte_array.h>
#include <zaf/io/stream/stream.h>
#include <zaf/internal/stream/memory_stream_impl.h>

namespace zaf::internal {

class ByteArrayStream : public MemoryStreamImpl {
public:
    explicit ByteArrayStream(StreamAccessMode access_mode) noexcept : 
        MemoryStreamImpl(access_mode) {

    }

    ByteArrayStream(const void* data, std::size_t size, StreamAccessMode access_mode) : 
        MemoryStreamImpl(access_mode),
        byte_array_(ByteArray::FromMemory(data, size)) {

    }

    explicit ByteArrayStream(std::size_t initial_size, StreamAccessMode access_mode) : 
        MemoryStreamImpl(access_mode) {

        byte_array_.Resize(initial_size);
    }

    HRESULT GetBufferInfo(std::byte** pointer, std::size_t* size) noexcept override {

        if (pointer) {
            *pointer = byte_array_.Data();
        }

        if (size) {
            *size = byte_array_.Size();
        }

        return S_OK;
    }

    HRESULT Resize(std::size_t new_size) noexcept override {
        try {
            byte_array_.Resize(new_size);
            return S_OK;
        }
        catch (...) {
            return E_OUTOFMEMORY;
        }
    }

    HRESULT Clone(std::unique_ptr<MemoryStreamImpl>& new_stream) noexcept override {
        try {
            new_stream.reset(new ByteArrayStream{ byte_array_, AccessMode() });
            return S_OK;
        }
        catch (const std::bad_alloc&) {
            return STG_E_INSUFFICIENTMEMORY;
        }
        catch (...) {
            return E_UNEXPECTED;
        }
    }

private:
    ByteArrayStream(ByteArray byte_array, StreamAccessMode access_mode) noexcept :
        MemoryStreamImpl(access_mode),
        byte_array_(std::move(byte_array)) {

    }

private:
    ByteArray byte_array_;
};

}