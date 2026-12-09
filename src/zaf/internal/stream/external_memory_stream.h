#pragma once

#include <zaf/base/error/precondition_error.h>
#include <zaf/internal/stream/memory_stream_impl.h>

namespace zaf::internal {

class ExternalMemoryStream : public MemoryStreamImpl {
public:
    ExternalMemoryStream(const void* memory, std::size_t size) :
        memory_(reinterpret_cast<std::byte*>(const_cast<void*>(memory))),
        size_(size),
        can_write_(false) {

        ZAF_EXPECT(memory);
    }

    ExternalMemoryStream(void* memory, std::size_t size) :
        memory_(reinterpret_cast<std::byte*>(memory)),
        size_(size),
        can_write_(true) {

        ZAF_EXPECT(memory);
    }

    bool CanWrite() noexcept override {
        return can_write_;
    }

    HRESULT GetInfo(std::byte** pointer, std::size_t* size) noexcept override {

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
            if (can_write_) {
                return std::make_unique<ExternalMemoryStream>(memory_, size_);
            }
            else {
                return std::make_unique<ExternalMemoryStream>(
                    static_cast<const void*>(memory_), size_);
            }
        }
        catch (...) {
            return nullptr;
        }
    }

private:
    std::byte* memory_{};
    std::size_t size_{};
    bool can_write_{};
};

}