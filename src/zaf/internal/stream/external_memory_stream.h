#pragma once

#include <zaf/base/error/precondition_error.h>
#include <zaf/io/stream/stream.h>
#include <zaf/internal/stream/memory_stream_impl.h>

namespace zaf::internal {

class ExternalMemoryStream : public MemoryStreamImpl {
public:
    ExternalMemoryStream(const void* memory, std::size_t size, StreamAccessMode access_mode) :
        MemoryStreamImpl(access_mode),
        memory_(reinterpret_cast<std::byte*>(const_cast<void*>(memory))),
        size_(size) {

        ZAF_EXPECT(memory);
    }

    HRESULT GetBufferInfo(std::byte** pointer, std::size_t* size) noexcept override {

        if (pointer) {
            *pointer = memory_;
        }

        if (size) {
            *size = size_;
        }

        return S_OK;
    }

    HRESULT Resize(std::size_t new_size) noexcept override {
        return E_NOTIMPL;
    }

    std::unique_ptr<MemoryStreamImpl> Clone() noexcept override {
        try {
            return std::make_unique<ExternalMemoryStream>(memory_, size_, AccessMode());
        }
        catch (...) {
            return nullptr;
        }
    }

private:
    std::byte* memory_{};
    std::size_t size_{};
};

}