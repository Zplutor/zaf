#pragma once

#include <optional>
#include <zaf/base/direct2d.h>
#include <zaf/base/windows/com/com_ptr.h>
#include <zaf/graphic/d2d/bitmap_brush.h>
#include <zaf/graphic/d2d/solid_color_brush.h>
#include <zaf/graphic/color.h>
#include <zaf/graphic/ellipse.h>
#include <zaf/graphic/d2d/bitmap_properties.h>
#include <zaf/graphic/wic/bitmap_source.h>
#include <zaf/graphic/d2d/interpolation_mode.h>
#include <zaf/graphic/d2d/layer.h>
#include <zaf/graphic/d2d/layer_parameters.h>
#include <zaf/graphic/matrix.h>
#include <zaf/graphic/rect.h>
#include <zaf/graphic/rounded_rect.h>
#include <zaf/graphic/d2d/stroke_style.h>
#include <zaf/graphic/d2d/geometry.h>
#include <zaf/graphic/d2d/render_bitmap.h>
#include <zaf/graphic/d2d/antialias_mode.h>
#include <zaf/graphic/d2d/compatible_renderer_properties.h>
#include <zaf/graphic/dwrite/text_format.h>
#include <zaf/graphic/dwrite/text_layout.h>

namespace zaf::d2d {

class BitmapRenderer;

class Renderer {
public:
    static Renderer FromPtr(COMPtr<ID2D1RenderTarget> ptr);

public:
    const COMPtr<ID2D1RenderTarget>& Ptr() const noexcept;

    float GetDPI() const noexcept;

    void SetDPI(float dpi) noexcept;

    BitmapRenderer CreateCompatibleRenderer(const CompatibleRendererProperties& properties);

    SolidColorBrush CreateSolidColorBrush(const Color& color);

    BitmapBrush CreateBitmapBrush(const RenderBitmap& bitmap);

    Layer CreateLayer();

    Layer CreateLayer(const Size& size);

    RenderBitmap CreateBitmap(const Size& size, const BitmapProperties& properties);

    RenderBitmap CreateBitmap(const wic::BitmapSource& image_source);

    void BeginDraw() noexcept;

    void EndDraw();

    void DrawLine(
        const Point& from_point,
        const Point& to_point,
        const Brush& brush,
        float stroke_width,
        const StrokeStyle* stroke_style) noexcept;

    void FillRectangle(const Rect& rect, const Brush& brush) noexcept;

    void DrawRectangle(
        const Rect& rect,
        const Brush& brush,
        float stroke_width,
        const StrokeStyle* stroke_style) noexcept;

    void FillRoundedRectangle(const RoundedRect& rounded_rect, const Brush& brush) noexcept;

    void DrawRoundedRectangle(
        const RoundedRect& rounded_rect,
        const Brush& brush,
        float stroke_width,
        const StrokeStyle* stroke_style) noexcept;

    void FillEllipse(const Ellipse& ellipse, const Brush& brush) noexcept;

    void DrawEllipse(
        const Ellipse& ellipse,
        const Brush& brush,
        float stroke_width,
        const StrokeStyle* stroke_style) noexcept;

    void FillGeometry(
        const Geometry& geometry,
        const Brush& brush,
        const Brush* opacity_brush) noexcept;

    void DrawGeometry(
        const Geometry& geometry,
        const Brush& brush,
        float stroke_width,
        const StrokeStyle* stroke_style) noexcept;

    void DrawTextFormat(
        const std::wstring& text,
        const dwrite::TextFormat& text_format,
        const Rect& rect,
        const Brush& brush) noexcept;

    void DrawTextLayout(
        const dwrite::TextLayout& text_layout,
        const Point& position,
        const Brush& brush) noexcept;

    void DrawBitmap(
        const RenderBitmap& bitmap,
        const Rect& destination_rect,
        float opacity,
        InterpolationMode interpolation_mode,
        const std::optional<Rect>& bitmap_rect) noexcept;

    void PushAxisAlignedClipping(const Rect& rect, AntialiasMode antialias_mode) noexcept;

    void PopAxisAlignedClipping() noexcept;

    void PushLayer(const Layer& layer, const LayerParameters& parameters) noexcept;

    void PopLayer() noexcept;

    void Clear() noexcept;

    void Clear(const Color& color) noexcept;

    void Transform(const TransformMatrix& transform_matrix) noexcept;

protected:
    explicit Renderer(COMPtr<ID2D1RenderTarget> ptr) noexcept;

private:
    Layer InnerCreateLayer(const Size* size);

    COMPtr<ID2D1RenderTarget> ptr_;
};

}
