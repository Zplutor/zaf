#pragma once

#include <zaf/base/byte_array.h>
#include <zaf/base/windows/com/stream/stream.h>
#include <zaf/base/windows/com/stream/internal/memory_stream_base.h>

namespace zaf::internal {

class ByteArrayStream : public MemoryStreamBase {
public:
    explicit ByteArrayStream(StreamAccessMode access_mode) noexcept;
    ByteArrayStream(const void* data, std::size_t size, StreamAccessMode access_mode);
    explicit ByteArrayStream(std::size_t initial_size, StreamAccessMode access_mode);

protected:
    HRESULT GetUnderlyingBufferInfo(std::byte** pointer, std::size_t* size) noexcept override;
    HRESULT ResizeUnderlyingBuffer(std::size_t new_size) noexcept override;

private:
    ByteArray byte_array_;
};

}