#pragma once

#include <zaf/base/error/precondition_error.h>
#include <zaf/io/stream/stream.h>
#include <zaf/internal/stream/memory_stream_base.h>

namespace zaf::internal {

class ExternalMemoryStream : public MemoryStreamBase {
public:
    ExternalMemoryStream(const void* memory, std::size_t size, StreamAccessMode access_mode) :
        MemoryStreamBase(access_mode),
        memory_(reinterpret_cast<std::byte*>(const_cast<void*>(memory))),
        size_(size) {

        ZAF_EXPECT(memory);
    }

    HRESULT GetUnderlyingBufferInfo(std::byte** pointer, std::size_t* size) noexcept override {

        if (pointer) {
            *pointer = memory_;
        }

        if (size) {
            *size = size_;
        }

        return S_OK;
    }

    HRESULT ResizeUnderlyingBuffer(std::size_t new_size) noexcept override {
        return E_NOTIMPL;
    }

    HRESULT CreateViewStream(std::unique_ptr<MemoryStreamBase>& view_stream) noexcept override {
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

private:
    std::byte* memory_{};
    std::size_t size_{};
};

}