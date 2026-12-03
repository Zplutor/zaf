#pragma once

#include <zaf/base/direct2d.h>
#include <zaf/base/error/precondition_error.h>
#include <zaf/base/windows/com_ptr.h>

namespace zaf::d2d {

/**
 Represents a brush.

 This is a base class of all concrete brush.
 */
class Brush {
public:
    explicit Brush(COMPtr<ID2D1Brush> ptr) : ptr_(std::move(ptr)) {
        ZAF_EXPECT(ptr_);
    }

    virtual ~Brush() = default;

    const COMPtr<ID2D1Brush>& Ptr() const noexcept {
        return ptr_;
    }

    /**
     Get opacity.
     */
    float GetOpacity() const {
        return Ptr()->GetOpacity();
    }

    /**
     Set opacity.
     */
    void SetOpacity(float opacity) {
        Ptr()->SetOpacity(opacity);
    }

private:
    COMPtr<ID2D1Brush> ptr_;
};

}