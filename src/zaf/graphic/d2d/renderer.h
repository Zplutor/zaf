#pragma once

#include <memory>
#include <optional>
#include <zaf/base/direct2d.h>
#include <zaf/base/error/precondition_error.h>
#include <zaf/base/windows/com_ptr.h>
#include <zaf/base/windows/com_error.h>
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
    explicit Renderer(COMPtr<ID2D1RenderTarget> ptr) : ptr_(std::move(ptr)) {
        ZAF_EXPECT(ptr_);
    }

    virtual ~Renderer() = default;

    const COMPtr<ID2D1RenderTarget>& Ptr() const noexcept {
        return ptr_;
    }

    float GetDPI() const noexcept {
        float x{};
        float y{};
        Ptr()->GetDpi(&x, &y);
        return x;
    }

    void SetDPI(float dpi) noexcept {
        Ptr()->SetDpi(dpi, dpi);
    }

    BitmapRenderer CreateCompatibleRenderer(const CompatibleRendererProperties& properties);

    SolidColorBrush CreateSolidColorBrush(const Color& color);

    BitmapBrush CreateBitmapBrush(const RenderBitmap& bitmap);

    Layer CreateLayer() {
        return InnerCreateLayer(nullptr);
    }

    Layer CreateLayer(const Size& size) {
        return InnerCreateLayer(&size);
    }

    RenderBitmap CreateBitmap(const Size& size, const BitmapProperties& properties);

    RenderBitmap CreateBitmap(const wic::BitmapSource& image_source);

    void BeginDraw() noexcept {
        Ptr()->BeginDraw();
    }

    void EndDraw() {
        HRESULT result = Ptr()->EndDraw();
        ZAF_THROW_IF_COM_ERROR(result);
    }

    void DrawLine(
        const Point& from_point,
        const Point& to_point,
        const Brush& brush,
        float stroke_width,
        const StrokeStyle* stroke_style) noexcept {

        Ptr()->DrawLine(
            from_point.ToD2D1POINT2F(),
            to_point.ToD2D1POINT2F(),
            brush.Ptr().Inner(),
            stroke_width,
            stroke_style ? stroke_style->Ptr().Inner() : nullptr);
    }

    void FillRectangle(const Rect& rect, const Brush& brush) noexcept {
        Ptr()->FillRectangle(rect.ToD2D1RECTF(), brush.Ptr().Inner());
    }

    void DrawRectangle(
        const Rect& rect,
        const Brush& brush,
        float stroke_width,
        const StrokeStyle* stroke_style) noexcept {

        Ptr()->DrawRectangle(
            rect.ToD2D1RECTF(),
            brush.Ptr().Inner(),
            stroke_width,
            stroke_style ? stroke_style->Ptr().Inner() : nullptr);
    }

    void FillRoundedRectangle(const RoundedRect& rounded_rect, const Brush& brush) noexcept {
        Ptr()->FillRoundedRectangle(rounded_rect.ToD2D1ROUNDEDRECT(), brush.Ptr().Inner());
    }

    void DrawRoundedRectangle(
        const RoundedRect& rounded_rect,
        const Brush& brush,
        float stroke_width,
        const StrokeStyle* stroke_style) noexcept {

        Ptr()->DrawRoundedRectangle(
            rounded_rect.ToD2D1ROUNDEDRECT(),
            brush.Ptr().Inner(),
            stroke_width,
            stroke_style ? stroke_style->Ptr().Inner() : nullptr);
    }

    void FillEllipse(const Ellipse& ellipse, const Brush& brush) noexcept {
        Ptr()->FillEllipse(ellipse.ToD2D1ELLIPSE(), brush.Ptr().Inner());
    }

    void DrawEllipse(
        const Ellipse& ellipse,
        const Brush& brush,
        float stroke_width,
        const StrokeStyle* stroke_style) noexcept {

        Ptr()->DrawEllipse(
            ellipse.ToD2D1ELLIPSE(),
            brush.Ptr().Inner(),
            stroke_width,
            stroke_style ? stroke_style->Ptr().Inner() : nullptr);
    }

    void FillGeometry(
        const Geometry& geometry,
        const Brush& brush,
        const Brush* opacity_brush) noexcept {

        Ptr()->FillGeometry(
            geometry.Ptr().Inner(),
            brush.Ptr().Inner(),
            opacity_brush ? opacity_brush->Ptr().Inner() : nullptr);
    }

    void DrawGeometry(
        const Geometry& geometry,
        const Brush& brush,
        float stroke_width,
        const StrokeStyle* stroke_style) noexcept {

        Ptr()->DrawGeometry(
            geometry.Ptr().Inner(),
            brush.Ptr().Inner(),
            stroke_width,
            stroke_style ? stroke_style->Ptr().Inner() : nullptr);
    }

    void DrawTextFormat(
        const std::wstring& text,
        const dwrite::TextFormat& text_format,
        const Rect& rect,
        const Brush& brush) noexcept {

        Ptr()->DrawText(
            text.c_str(),
            static_cast<UINT32>(text.length()),
            text_format.Ptr().Inner(),
            rect.ToD2D1RECTF(),
            brush.Ptr().Inner());
    }

    void DrawTextLayout(
        const dwrite::TextLayout& text_layout,
        const Point& position,
        const Brush& brush) noexcept {

        Ptr()->DrawTextLayout(
            position.ToD2D1POINT2F(), 
            text_layout.Inner().Inner(),
            brush.Ptr().Inner());
    }

    void DrawBitmap(
        const RenderBitmap& bitmap,
        const Rect& destination_rect,
        float opacity,
        InterpolationMode interpolation_mode,
        const std::optional<Rect>& bitmap_rect) noexcept;

    void PushAxisAlignedClipping(const Rect& rect, AntialiasMode antialias_mode) noexcept {
        Ptr()->PushAxisAlignedClip(
            rect.ToD2D1RECTF(), 
            static_cast<D2D1_ANTIALIAS_MODE>(antialias_mode));
    }

    void PopAxisAlignedClipping() noexcept {
        Ptr()->PopAxisAlignedClip();
    }

    void PushLayer(const Layer& layer, const LayerParameters& parameters) noexcept;

    void PopLayer() noexcept {
        Ptr()->PopLayer();
    }

    void Clear() noexcept {
        Ptr()->Clear();
    }

    void Clear(const Color& color) noexcept {
        Ptr()->Clear(color.ToD2D1COLORF());
    }

    void Transform(const TransformMatrix& transform_matrix) noexcept {
        Ptr()->SetTransform(transform_matrix.ToD2D1MATRIX3X2F());
    }

private:
    Layer InnerCreateLayer(const Size* size);

    COMPtr<ID2D1RenderTarget> ptr_;
};

}