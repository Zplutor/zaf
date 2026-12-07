#pragma once

#include <dwrite.h>
#include <zaf/base/error/precondition_error.h>
#include <zaf/base/windows/com/com_ptr.h>

namespace zaf::dwrite {

class TextInlineObject {
public:
    static TextInlineObject FromPtr(COMPtr<IDWriteInlineObject> ptr) {
        ZAF_EXPECT(ptr);
        return TextInlineObject{ std::move(ptr) };
    }

    const COMPtr<IDWriteInlineObject>& Ptr() const noexcept {
        return ptr_;
    }

protected:
    explicit TextInlineObject(COMPtr<IDWriteInlineObject> ptr) noexcept : ptr_(std::move(ptr)) { }

private:
    COMPtr<IDWriteInlineObject> ptr_;
};

}