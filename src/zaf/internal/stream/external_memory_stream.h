#pragma once

#include <zaf/io/stream/stream.h>
#include <zaf/internal/stream/memory_stream_base.h>

namespace zaf::internal {

class ExternalMemoryStream : public MemoryStreamBase {
public:
    ExternalMemoryStream(const void* memory, std::size_t size, StreamAccessMode access_mode);

    HRESULT GetUnderlyingBufferInfo(std::byte** pointer, std::size_t* size) noexcept override;
    HRESULT ResizeUnderlyingBuffer(std::size_t new_size) noexcept override;
    HRESULT CreateViewStream(std::unique_ptr<MemoryStreamBase>& view_stream) noexcept override;

private:
    std::byte* memory_{};
    std::size_t size_{};
};

}
