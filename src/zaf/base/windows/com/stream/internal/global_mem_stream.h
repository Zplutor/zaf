#pragma once

#include <optional>
#include <zaf/base/windows/global_mem.h>
#include <zaf/base/windows/com/stream/stream.h>
#include <zaf/base/windows/com/stream/internal/memory_stream_base.h>

namespace zaf::internal {

class GlobalMemStream : public MemoryStreamBase {
public:
    GlobalMemStream(HGLOBAL handle, StreamAccessMode access_mode, bool is_adopted);
    ~GlobalMemStream();

protected:
    HRESULT GetUnderlyingBufferInfo(std::byte** pointer, std::size_t* size) noexcept override;
    HRESULT ResizeUnderlyingBuffer(std::size_t new_size) noexcept override;

private:
    GlobalMem global_mem_;
    std::optional<GlobalMemLock<LPVOID>> lock_;
    const bool is_adopted_{};
};

}
