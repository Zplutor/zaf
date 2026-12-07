#pragma once

#include <d2d1.h>
#include <zaf/base/windows/com/com_ptr.h>
#include <zaf/graphic/d2d/ellipse_geometry.h>
#include <zaf/graphic/d2d/path_geometry.h>
#include <zaf/graphic/d2d/rectangle_geometry.h>
#include <zaf/graphic/d2d/renderer.h>
#include <zaf/graphic/d2d/renderer_properties.h>
#include <zaf/graphic/d2d/rounded_rectangle_geometry.h>
#include <zaf/graphic/d2d/stroke_style.h>
#include <zaf/graphic/d2d/stroke_style_properties.h>
#include <zaf/graphic/d2d/transformed_geometry.h>
#include <zaf/graphic/d2d/window_renderer.h>
#include <zaf/graphic/ellipse.h>
#include <zaf/graphic/wic/bitmap.h>

namespace zaf::d2d {

class Direct2DFactory {
public:
    static Direct2DFactory FromPtr(COMPtr<ID2D1Factory> ptr);

public:
    const COMPtr<ID2D1Factory>& Ptr() const noexcept;

    WindowRenderer CreateWindowRenderer(HWND window_handle);

    Renderer CreateBitmapRenderer(
        const wic::Bitmap& image_source,
        const RendererProperties& properties);

    RectangleGeometry CreateRectangleGeometry(const Rect& rect);

    RoundedRectangleGeometry CreateRoundedRectangleGeometry(const RoundedRect& rounded_rect);

    EllipseGeometry CreateEllipseGeometry(const Ellipse& ellipse);

    PathGeometry CreatePathGeometry();

    TransformedGeometry CreateTransformedGeometry(
        const Geometry& geometry,
        const TransformMatrix& transform_matrix);

    StrokeStyle CreateStrokeStyle(const StrokeStyleProperties& properties);

protected:
    explicit Direct2DFactory(COMPtr<ID2D1Factory> ptr) noexcept;

private:
    COMPtr<ID2D1Factory> ptr_;
};

}
