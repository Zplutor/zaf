#pragma once

#include <zaf/graphic/d2d/renderer.h>

namespace zaf::d2d {

class BitmapRenderer : public Renderer {
public:
    static BitmapRenderer FromPtr(COMPtr<ID2D1BitmapRenderTarget> ptr);

public:
    RenderBitmap GetBitmap() const;

    const COMPtr<ID2D1BitmapRenderTarget>& Ptr() const noexcept;

protected:
    explicit BitmapRenderer(COMPtr<ID2D1BitmapRenderTarget> ptr) noexcept;

private:
    COMPtr<ID2D1BitmapRenderTarget> ptr_;
};

}