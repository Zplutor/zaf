#pragma once

#include <dwrite.h>
#include <zaf/base/error/precondition_error.h>
#include <zaf/base/windows/com_ptr.h>

namespace zaf::dwrite {

class TextInlineObject {
public:
    explicit TextInlineObject(COMPtr<IDWriteInlineObject> ptr) : ptr_(std::move(ptr)) {
        ZAF_EXPECT(ptr_);
    }

    const COMPtr<IDWriteInlineObject>& Ptr() const noexcept {
        return ptr_;
    }

private:
    COMPtr<IDWriteInlineObject> ptr_;
};

}