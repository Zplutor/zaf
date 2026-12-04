#pragma once

#include <zaf/base/error/precondition_error.h>
#include <zaf/graphic/d2d/geometry.h>
#include <zaf/graphic/rounded_rect.h>

namespace zaf::d2d {

class RoundedRectangleGeometry : public Geometry {
public:
    static RoundedRectangleGeometry FromPtr(COMPtr<ID2D1RoundedRectangleGeometry> ptr) {
        ZAF_EXPECT(ptr);
        return RoundedRectangleGeometry{ std::move(ptr) };
    }

    RoundedRect GetRoundedRect() const {
        D2D1_ROUNDED_RECT rounded_rect = { 0 };
        Ptr()->GetRoundedRect(&rounded_rect);
        return RoundedRect::FromD2D1ROUNDEDRECT(rounded_rect);
    }

    const COMPtr<ID2D1RoundedRectangleGeometry>& Ptr() const noexcept {
        return ptr_;
    }

protected:
    explicit RoundedRectangleGeometry(COMPtr<ID2D1RoundedRectangleGeometry> ptr) noexcept :
        Geometry(ptr),
        ptr_(std::move(ptr)) { }

private:
    COMPtr<ID2D1RoundedRectangleGeometry> ptr_;
};

}