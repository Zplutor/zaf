#pragma once

#include <zaf/base/non_copyable.h>
#include <zaf/base/windows/com/stream/i_memory_stream.h>
#include <zaf/base/windows/com/stream/stream.h>

namespace zaf::internal {

class MemoryStreamView;

class MemoryStreamBase : public IMemoryStream, NonCopyableNonMovable {
public:
    explicit MemoryStreamBase(StreamAccessMode access_mode) noexcept;
    virtual ~MemoryStreamBase() = default;

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** object) override;
    ULONG STDMETHODCALLTYPE AddRef() override;
    ULONG STDMETHODCALLTYPE Release() override;

    HRESULT STDMETHODCALLTYPE Read(
        void* buffer,
        ULONG expected_read_size,
        ULONG* actual_read_size) override;

    HRESULT STDMETHODCALLTYPE Write(const void* pv, ULONG cb, ULONG* written_size) override;

    HRESULT STDMETHODCALLTYPE Seek(
        LARGE_INTEGER offset,
        DWORD origin,
        ULARGE_INTEGER* new_position) override;

    HRESULT STDMETHODCALLTYPE SetSize(ULARGE_INTEGER libNewSize) override;

    HRESULT STDMETHODCALLTYPE CopyTo(
        IStream* other_stream,
        ULARGE_INTEGER size,
        ULARGE_INTEGER* actual_read_size,
        ULARGE_INTEGER* actual_write_size) override;

    HRESULT STDMETHODCALLTYPE Commit(DWORD grfCommitFlags) override;
    HRESULT STDMETHODCALLTYPE Revert(void) override;

    HRESULT STDMETHODCALLTYPE LockRegion(
        ULARGE_INTEGER libOffset,
        ULARGE_INTEGER cb,
        DWORD dwLockType) override;

    HRESULT STDMETHODCALLTYPE UnlockRegion(
        ULARGE_INTEGER libOffset,
        ULARGE_INTEGER cb,
        DWORD dwLockType) override;

    HRESULT STDMETHODCALLTYPE Stat(STATSTG* state, DWORD grfStatFlag) override;
    HRESULT STDMETHODCALLTYPE Clone(IStream** new_stream) override;

    HRESULT STDMETHODCALLTYPE GetBuffer(LPCVOID* buffer) override;

    virtual HRESULT GetUnderlyingBufferInfo(std::byte** pointer, std::size_t* size) noexcept = 0;
    virtual HRESULT ResizeUnderlyingBuffer(std::size_t new_size) noexcept = 0;
    virtual HRESULT CreateViewStream(std::unique_ptr<MemoryStreamBase>& view_stream) noexcept;

    StreamAccessMode AccessMode() const noexcept;
    bool CanRead() const noexcept;
    bool CanWrite() const noexcept;

private:
    const StreamAccessMode access_mode_{};
    ULONG reference_count_{ 1 };
    std::size_t seek_position_{};
};

}