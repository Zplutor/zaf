#pragma once

#include <optional>
#include <zaf/base/error/precondition_error.h>
#include <zaf/base/windows/global_mem.h>
#include <zaf/internal/stream/memory_stream_impl.h>

namespace zaf::internal {

class GlobalMemStream : public MemoryStreamImpl {
public:
    explicit GlobalMemStream(const GlobalMem& global_mem) :
        global_mem_(const_cast<GlobalMem&>(global_mem)),
        can_write_(false) {

        ZAF_EXPECT(global_mem_);
    }

    explicit GlobalMemStream(GlobalMem& global_mem) :
        global_mem_(global_mem), 
        can_write_(true) {

        ZAF_EXPECT(global_mem_);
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

            if (can_write_) {
                return std::make_unique<GlobalMemStream>(global_mem_);
            }
            else {
                return std::make_unique<GlobalMemStream>(
                    static_cast<const GlobalMem&>(global_mem_));
            }
        }
        catch (...) {
            return nullptr;
        }
    }

private:
    GlobalMem& global_mem_;
    std::optional<GlobalMemLock<LPVOID>> lock_;
    bool can_write_{};
};

}