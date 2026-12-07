#include <zaf/graphic/d2d/renderer.h>
#include <atlbase.h>
#include <zaf/application.h>
#include <zaf/base/error/precondition_error.h>
#include <zaf/graphic/wic/imaging_factory.h>
#include <zaf/graphic/d2d/bitmap_renderer.h>
#include <zaf/graphic/graphic_factory.h>

namespace zaf::d2d {

Renderer Renderer::FromPtr(COMPtr<ID2D1RenderTarget> ptr) {
    ZAF_EXPECT(ptr);
    return Renderer{ std::move(ptr) };
}


Renderer::Renderer(COMPtr<ID2D1RenderTarget> ptr) noexcept : ptr_(std::move(ptr)) {

}


const COMPtr<ID2D1RenderTarget>& Renderer::Ptr() const noexcept {
    return ptr_;
}


float Renderer::GetDPI() const noexcept {
    float x{};
    float y{};
    Ptr()->GetDpi(&x, &y);
    return x;
}


void Renderer::SetDPI(float dpi) noexcept {
    Ptr()->SetDpi(dpi, dpi);
}


BitmapRenderer Renderer::CreateCompatibleRenderer(const CompatibleRendererProperties& properties) {
    
    D2D1_SIZE_F d2d_desired_size;
    D2D1_SIZE_U d2d_desired_pixel_size;

    D2D1_SIZE_F* d2d_desired_size_pointer = nullptr;
    D2D1_SIZE_U* d2d_desired_pixel_size_pointer = nullptr;

    const auto& desired_size = properties.DesiredSize();
    if (desired_size.has_value()) {
        d2d_desired_size = desired_size->ToD2D1SIZEF();
        d2d_desired_size_pointer = &d2d_desired_size;
    }

    const auto& desired_pixel_size = properties.DesiredPixelSize();
    if (desired_pixel_size.has_value()) {
        d2d_desired_pixel_size = desired_pixel_size->ToD2D1SIZEU();
        d2d_desired_pixel_size_pointer = &d2d_desired_pixel_size;
    }

    COMPtr<ID2D1BitmapRenderTarget> inner;
    HRESULT com_error = Ptr()->CreateCompatibleRenderTarget(
        d2d_desired_size_pointer, 
        d2d_desired_pixel_size_pointer,
        nullptr,
        static_cast<D2D1_COMPATIBLE_RENDER_TARGET_OPTIONS>(properties.Options()), 
        inner.Reset());

    ZAF_THROW_IF_COM_ERROR(com_error);
    return BitmapRenderer::FromPtr(std::move(inner));
}


SolidColorBrush Renderer::CreateSolidColorBrush(const Color& color) {

    COMPtr<ID2D1SolidColorBrush> inner;
    HRESULT result = Ptr()->CreateSolidColorBrush(color.ToD2D1COLORF(), inner.Reset());

    ZAF_THROW_IF_COM_ERROR(result);
    return SolidColorBrush::FromPtr(std::move(inner));
}


BitmapBrush Renderer::CreateBitmapBrush(const RenderBitmap& bitmap) {

    COMPtr<ID2D1BitmapBrush> inner;
    HRESULT result = Ptr()->CreateBitmapBrush(bitmap.Ptr().Inner(), inner.Reset());

    ZAF_THROW_IF_COM_ERROR(result);
    return BitmapBrush::FromPtr(std::move(inner));
}


Layer Renderer::CreateLayer() {
    return InnerCreateLayer(nullptr);
}


Layer Renderer::CreateLayer(const Size& size) {
    return InnerCreateLayer(&size);
}


RenderBitmap Renderer::CreateBitmap(const Size& size, const BitmapProperties& properties) {

    COMPtr<ID2D1Bitmap> inner;
    HRESULT com_error = Ptr()->CreateBitmap(
        size.ToD2D1SIZEU(),
        properties.Inner(), 
        inner.Reset());

    ZAF_THROW_IF_COM_ERROR(com_error);
    return RenderBitmap::FromPtr(std::move(inner));
}


RenderBitmap Renderer::CreateBitmap(const wic::BitmapSource& image_source) {

    auto wic_image_factory_handle = zaf::App().ImagingFactory().Ptr();

    COMPtr<IWICFormatConverter> format_converter;
    HRESULT result = wic_image_factory_handle->CreateFormatConverter(format_converter.Reset());

    ZAF_THROW_IF_COM_ERROR(result);

    result = format_converter->Initialize(
        image_source.Ptr().Inner(),
        GUID_WICPixelFormat32bppPBGRA,
        WICBitmapDitherTypeNone,
        nullptr,
        0.f,
        WICBitmapPaletteTypeCustom);

    ZAF_THROW_IF_COM_ERROR(result);

    COMPtr<ID2D1Bitmap> inner;
    result = Ptr()->CreateBitmapFromWicBitmap(format_converter.Inner(), inner.Reset());

    ZAF_THROW_IF_COM_ERROR(result);
    return RenderBitmap::FromPtr(std::move(inner));
}


void Renderer::BeginDraw() noexcept {
    Ptr()->BeginDraw();
}


void Renderer::EndDraw() {
    HRESULT result = Ptr()->EndDraw();
    ZAF_THROW_IF_COM_ERROR(result);
}


void Renderer::DrawLine(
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


void Renderer::FillRectangle(const Rect& rect, const Brush& brush) noexcept {
    Ptr()->FillRectangle(rect.ToD2D1RECTF(), brush.Ptr().Inner());
}


void Renderer::DrawRectangle(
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


void Renderer::FillRoundedRectangle(const RoundedRect& rounded_rect, const Brush& brush) noexcept {
    Ptr()->FillRoundedRectangle(rounded_rect.ToD2D1ROUNDEDRECT(), brush.Ptr().Inner());
}


void Renderer::DrawRoundedRectangle(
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


void Renderer::FillEllipse(const Ellipse& ellipse, const Brush& brush) noexcept {
    Ptr()->FillEllipse(ellipse.ToD2D1ELLIPSE(), brush.Ptr().Inner());
}


void Renderer::DrawEllipse(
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


void Renderer::FillGeometry(
    const Geometry& geometry,
    const Brush& brush,
    const Brush* opacity_brush) noexcept {

    Ptr()->FillGeometry(
        geometry.Ptr().Inner(),
        brush.Ptr().Inner(),
        opacity_brush ? opacity_brush->Ptr().Inner() : nullptr);
}


void Renderer::DrawGeometry(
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


void Renderer::DrawTextFormat(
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


void Renderer::DrawTextLayout(
    const dwrite::TextLayout& text_layout,
    const Point& position,
    const Brush& brush) noexcept {

    Ptr()->DrawTextLayout(
        position.ToD2D1POINT2F(),
        text_layout.Ptr().Inner(),
        brush.Ptr().Inner());
}


void Renderer::DrawBitmap(
    const RenderBitmap& bitmap,
    const Rect& destination_rect,
    float opacity,
    InterpolationMode interpolation_mode,
    const std::optional<Rect>& bitmap_rect) noexcept {

    std::optional<D2D1_RECT_F> d2d1_rect;
    if (bitmap_rect) {
        d2d1_rect = bitmap_rect->ToD2D1RECTF();
    }

    Ptr()->DrawBitmap(
        bitmap.Ptr().Inner(),
        destination_rect.ToD2D1RECTF(),
        opacity,
        static_cast<D2D1_BITMAP_INTERPOLATION_MODE>(interpolation_mode),
        d2d1_rect ? &*d2d1_rect : nullptr);
}


void Renderer::PushAxisAlignedClipping(const Rect& rect, AntialiasMode antialias_mode) noexcept {
    Ptr()->PushAxisAlignedClip(
        rect.ToD2D1RECTF(),
        static_cast<D2D1_ANTIALIAS_MODE>(antialias_mode));
}


void Renderer::PopAxisAlignedClipping() noexcept {
    Ptr()->PopAxisAlignedClip();
}


void Renderer::PushLayer(const Layer& layer, const LayerParameters& parameters) noexcept {
    Ptr()->PushLayer(parameters.Inner(), layer.Ptr().Inner());
}


void Renderer::PopLayer() noexcept {
    Ptr()->PopLayer();
}


void Renderer::Clear() noexcept {
    Ptr()->Clear();
}


void Renderer::Clear(const Color& color) noexcept {
    Ptr()->Clear(color.ToD2D1COLORF());
}


void Renderer::Transform(const TransformMatrix& transform_matrix) noexcept {
    Ptr()->SetTransform(transform_matrix.ToD2D1MATRIX3X2F());
}


Layer Renderer::InnerCreateLayer(const Size* size) {

    COMPtr<ID2D1Layer> layer_inner;
    HRESULT result = 0;
    if (size != nullptr) {
        Ptr()->CreateLayer(size->ToD2D1SIZEF(), layer_inner.Reset());
    }
    else {
        Ptr()->CreateLayer(layer_inner.Reset());
    }

    ZAF_THROW_IF_COM_ERROR(result);
    return Layer::FromPtr(std::move(layer_inner));
}

}
