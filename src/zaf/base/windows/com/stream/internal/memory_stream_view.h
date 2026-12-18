#pragma once

#include <zaf/base/windows/com/stream/internal/memory_stream_base.h>

namespace zaf::internal {

class MemoryStreamView : public MemoryStreamBase {
public:
    explicit MemoryStreamView(COMPtr<MemoryStreamBase> underlying_stream) noexcept;

protected:
    HRESULT GetUnderlyingBufferInfo(std::byte** pointer, std::size_t* size) noexcept override;
    HRESULT ResizeUnderlyingBuffer(std::size_t new_size) noexcept override;
    HRESULT CreateViewStream(std::unique_ptr<MemoryStreamBase>& view_stream) noexcept override;

private:
    COMPtr<MemoryStreamBase> underlying_stream_;
};

}
