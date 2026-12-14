#pragma once

#include <zaf/internal/stream/byte_array_stream.h>
#include <zaf/internal/stream/memory_stream_base.h>

namespace zaf::internal {

class ByteArrayViewStream : public MemoryStreamBase {
public:
    explicit ByteArrayViewStream(COMPtr<ByteArrayStream> underlying_stream) noexcept;

protected:
    HRESULT GetUnderlyingBufferInfo(std::byte** pointer, std::size_t* size) noexcept override;
    HRESULT ResizeUnderlyingBuffer(std::size_t new_size) noexcept override;
    HRESULT CreateViewStream(std::unique_ptr<MemoryStreamBase>& view_stream) noexcept override;

private:
    COMPtr<ByteArrayStream> underlying_stream_;
};

}