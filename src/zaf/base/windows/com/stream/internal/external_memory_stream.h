#pragma once

#include <zaf/base/windows/com/stream/stream.h>
#include <zaf/base/windows/com/stream/internal/memory_stream_base.h>

namespace zaf::internal {

class ExternalMemoryStream : public MemoryStreamBase {
public:
    ExternalMemoryStream(const void* memory, std::size_t size, StreamAccessMode access_mode);

protected:
    HRESULT GetUnderlyingBufferInfo(std::byte** pointer, std::size_t* size) noexcept override;
    HRESULT ResizeUnderlyingBuffer(std::size_t new_size) noexcept override;

private:
    std::byte* memory_{};
    std::size_t size_{};
};

}
