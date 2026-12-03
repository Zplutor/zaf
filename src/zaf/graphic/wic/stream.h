#pragma once

#include <wincodec.h>
#include <zaf/base/error/precondition_error.h>
#include <zaf/base/windows/com_ptr.h>
#include <zaf/base/windows/com_error.h>
#include <zaf/io/stream/stream.h>

namespace zaf::wic {

class Stream {
public:
    explicit Stream(COMPtr<IWICStream> ptr) : ptr_(std::move(ptr)) {
        ZAF_EXPECT(ptr_);
    }

    const COMPtr<IWICStream>& Ptr() const noexcept {
        return ptr_;
    }

    void InitializeFromMemory(void* data, std::size_t size) {
        HRESULT com_error = Ptr()->InitializeFromMemory(
            reinterpret_cast<BYTE*>(data),
            static_cast<DWORD>(size));
        ZAF_THROW_IF_COM_ERROR(com_error);
    }

    void InitializeFromStream(const zaf::Stream& stream) {
        HRESULT com_error = Ptr()->InitializeFromIStream(stream.Ptr().Inner());
        ZAF_THROW_IF_COM_ERROR(com_error);
    }

private:
    COMPtr<IWICStream> ptr_;
};

}