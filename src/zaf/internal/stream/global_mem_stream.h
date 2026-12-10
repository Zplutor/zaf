#pragma once

#include <optional>
#include <zaf/base/error/precondition_error.h>
#include <zaf/base/windows/global_mem.h>
#include <zaf/internal/stream/memory_stream_impl.h>

namespace zaf::internal {

class GlobalMemStream : public MemoryStreamImpl {
public:
    GlobalMemStream(HGLOBAL handle, bool can_write, bool is_adopted) :
        global_mem_(handle),
        can_write_(can_write),
        is_adopted_(is_adopted) {

        ZAF_EXPECT(global_mem_);
    }

    ~GlobalMemStream() {
        if (!is_adopted_) {
            auto abandoned = global_mem_.Detach();
        }
    }

    bool CanWrite() noexcept override {
        return can_write_;
    }

    HRESULT GetInfo(std::byte** pointer, std::size_t* size) noexcept override {

        try {
            if (!lock_) {
                lock_.emplace(global_mem_.Lock());
            }

            if (pointer) {
                *pointer = reinterpret_cast<std::byte*>(lock_->Pointer());
            }

            if (size) {
                *size = global_mem_.Size();
            }
            return S_OK;
        }
        catch (...) {
            return E_UNEXPECTED;
        }
    }

    HRESULT Resize(std::size_t new_size) noexcept override {

        if (!can_write_) {
            return E_NOTIMPL;
        }

        try {
            if (lock_) {
                lock_.reset();
            }
            global_mem_.ReAlloc(new_size);
            return S_OK;
        }
        catch (...) {
            return E_OUTOFMEMORY;
        }
    }

    std::unique_ptr<MemoryStreamImpl> Clone() noexcept override {
        try {
            if (lock_) {
                lock_.reset();
            }

            if (is_adopted_) {

                auto mem_size = global_mem_.Size();
                auto cloned_mem = GlobalMem::Alloc(mem_size, GlobalMemFlags::Fixed);

                auto cloned_lock = cloned_mem.Lock();
                auto original_lock = global_mem_.Lock();
                std::memcpy(cloned_lock.Pointer(), original_lock.Pointer(), mem_size);

                return std::make_unique<GlobalMemStream>(cloned_mem.Detach(), can_write_, true);
            }
            else {
                return std::make_unique<GlobalMemStream>(global_mem_.Handle(), can_write_, false);
            }
        }
        catch (...) {
            return nullptr;
        }
    }

private:
    GlobalMem global_mem_;
    std::optional<GlobalMemLock<LPVOID>> lock_;
    const bool can_write_{};
    const bool is_adopted_{};
};

}