#pragma once

#include <zaf/base/direct2d.h>
#include <zaf/base/error/precondition_error.h>
#include <zaf/base/windows/com/com_ptr.h>
#include <zaf/base/windows/com/com_error.h>
#include <zaf/graphic/d2d/bitmap_properties.h>
#include <zaf/graphic/rect.h>

namespace zaf::d2d {

class Renderer;

class RenderBitmap {
public:
    static RenderBitmap FromPtr(COMPtr<ID2D1Bitmap> ptr) {
        ZAF_EXPECT(ptr);
        return RenderBitmap{ std::move(ptr) };
    }

    const COMPtr<ID2D1Bitmap>& Ptr() const noexcept {
        return ptr_;
    }

    /**
     Get the size, in device-independent pixels (DIPs), of the bitmap.
     */
    Size GetSize() const {
        return Size::FromD2D1SIZEF(Ptr()->GetSize());
    }

    /**
     Get the size, in device-dependent units (pixels), of the bitmap.
     */
    Size GetPixelSize() const {
        return Size::FromD2D1SIZEU(Ptr()->GetPixelSize());
    }

    /**
     Get dots per inch (DPI) of the bitmap.

     @return
         The first in returned pair is horizontal DPI, and
         the second is vertical DPI.
     */
    std::pair<float, float> GetDpi() const {
        std::pair<float, float> pair;
        Ptr()->GetDpi(&pair.first, &pair.second);
        return pair;
    }

    PixelProperties GetPixelProperties() const {
        return PixelProperties{ Ptr()->GetPixelFormat() };
    }

    void CopyFromBitmap(const RenderBitmap& bitmap) {
        HRESULT com_error = Ptr()->CopyFromBitmap(nullptr, bitmap.Ptr().Inner(), nullptr);
        ZAF_THROW_IF_COM_ERROR(com_error);
    }

    void CopyFromRenderer(
        const d2d::Renderer& renderer,
        const Rect& renderer_rect,
        const Point& to_position);

protected:
    explicit RenderBitmap(COMPtr<ID2D1Bitmap> ptr) noexcept : ptr_(std::move(ptr)) { }

private:
    COMPtr<ID2D1Bitmap> ptr_;
};

}