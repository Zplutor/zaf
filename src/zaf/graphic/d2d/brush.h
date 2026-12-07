#pragma once

#include <zaf/base/direct2d.h>
#include <zaf/base/error/precondition_error.h>
#include <zaf/base/windows/com/com_ptr.h>

namespace zaf::d2d {

/**
 Represents a brush.

 This is a base class of all concrete brush.
 */
class Brush {
public:
    static Brush FromPtr(COMPtr<ID2D1Brush> ptr) {
        ZAF_EXPECT(ptr);
        return Brush{ std::move(ptr) };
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

protected:
    explicit Brush(COMPtr<ID2D1Brush> ptr) noexcept : ptr_(std::move(ptr)) { }

private:
    COMPtr<ID2D1Brush> ptr_;
};

}