#pragma once

#include <zaf/base/error/precondition_error.h>
#include <zaf/graphic/rect.h>
#include <zaf/graphic/d2d/geometry.h>

namespace zaf::d2d {

/**
 Represents a rectangle.   

 You can create instances via Direct2DFactory::CreateRectangleGeometry.
 */
class RectangleGeometry : public Geometry {
public:
    static RectangleGeometry FromPtr(COMPtr<ID2D1RectangleGeometry> ptr) {
        ZAF_EXPECT(ptr);
        return RectangleGeometry{ std::move(ptr) };
    }

    /**
     Get the rectangle area.
     */
    Rect GetRect() const {

        D2D1_RECT_F rect = { 0 };
        Ptr()->GetRect(&rect);
        return Rect::FromD2D1RECTF(rect);
    }

    const COMPtr<ID2D1RectangleGeometry>& Ptr() const noexcept {
        return ptr_;
    }

protected:
    explicit RectangleGeometry(COMPtr<ID2D1RectangleGeometry> ptr) noexcept :
        Geometry(ptr),
        ptr_(std::move(ptr)) { }

private:
    COMPtr<ID2D1RectangleGeometry> ptr_;
};

}