#pragma once

#include <zaf/base/error/precondition_error.h>
#include <zaf/graphic/d2d/brush.h>
#include <zaf/graphic/d2d/interpolation_mode.h>
#include <zaf/graphic/d2d/render_bitmap.h>

namespace zaf::d2d {

class BitmapBrush : public Brush {
public:
    static BitmapBrush FromPtr(COMPtr<ID2D1BitmapBrush> ptr) {
        ZAF_EXPECT(ptr);
        return BitmapBrush{ std::move(ptr) };
    }

    const RenderBitmap GetBitmap() const {
        COMPtr<ID2D1Bitmap> inner;
        Ptr()->GetBitmap(inner.Reset());
        return RenderBitmap::FromPtr(std::move(inner));
    }

    void SetBitmap(const RenderBitmap& bitmap) {
        Ptr()->SetBitmap(bitmap.Ptr().Inner());
    }

    InterpolationMode GetInterpolationMode() const {
        return static_cast<InterpolationMode>(Ptr()->GetInterpolationMode());
    }

    void SetInterpolationMode(InterpolationMode mode) {
        Ptr()->SetInterpolationMode(static_cast<D2D1_BITMAP_INTERPOLATION_MODE>(mode));
    }

    const COMPtr<ID2D1BitmapBrush>& Ptr() const noexcept {
        return ptr_;
    }

protected:
    explicit BitmapBrush(COMPtr<ID2D1BitmapBrush> ptr) noexcept :
        Brush(ptr),
        ptr_(std::move(ptr)) { }

private:
    COMPtr<ID2D1BitmapBrush> ptr_;
};

}