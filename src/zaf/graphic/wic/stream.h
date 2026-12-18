#pragma once

#include <wincodec.h>
#include <zaf/base/error/precondition_error.h>
#include <zaf/base/windows/com/com_ptr.h>
#include <zaf/base/windows/com/com_error.h>
#include <zaf/base/windows/com/stream/stream.h>

namespace zaf::wic {

class Stream {
public:
    static Stream FromPtr(COMPtr<IWICStream> ptr) {
        ZAF_EXPECT(ptr);
        return Stream{ std::move(ptr) };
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

protected:
    explicit Stream(COMPtr<IWICStream> ptr) noexcept : ptr_(std::move(ptr)) { }

private:
    COMPtr<IWICStream> ptr_;
};

}