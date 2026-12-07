#include <zaf/graphic/d2d/direct2d_factory.h>
#include <zaf/base/direct2d.h>
#include <zaf/base/error/precondition_error.h>
#include <zaf/base/windows/com/com_error.h>
#include <zaf/base/windows/win32_error.h>

namespace zaf::d2d {

Direct2DFactory Direct2DFactory::FromPtr(COMPtr<ID2D1Factory> ptr) {
    ZAF_EXPECT(ptr);
    return Direct2DFactory{ std::move(ptr) };
}


Direct2DFactory::Direct2DFactory(COMPtr<ID2D1Factory> ptr) noexcept : ptr_(std::move(ptr)) {

}


const COMPtr<ID2D1Factory>& Direct2DFactory::Ptr() const noexcept {
    return ptr_;
}


WindowRenderer Direct2DFactory::CreateWindowRenderer(HWND window_handle) {

    RECT window_rect = { 0 };
    if (!GetClientRect(window_handle, &window_rect)) {
        ZAF_THROW_IF_WIN32_ERROR(GetLastError());
    }

    D2D1_SIZE_U renderer_size = D2D1::SizeU(
        window_rect.right - window_rect.left,
        window_rect.bottom - window_rect.top
    );

    D2D1_RENDER_TARGET_PROPERTIES renderer_properties = D2D1::RenderTargetProperties();
    renderer_properties.usage |= D2D1_RENDER_TARGET_USAGE_GDI_COMPATIBLE;
    renderer_properties.pixelFormat.alphaMode = D2D1_ALPHA_MODE_IGNORE;
    renderer_properties.pixelFormat.format = DXGI_FORMAT_B8G8R8A8_UNORM;

    COMPtr<ID2D1HwndRenderTarget> ptr;
    HRESULT hresult = Ptr()->CreateHwndRenderTarget(
        renderer_properties,
        D2D1::HwndRenderTargetProperties(window_handle, renderer_size),
        ptr.Reset());

    ZAF_THROW_IF_COM_ERROR(hresult);
    return WindowRenderer::FromPtr(std::move(ptr));
}


Renderer Direct2DFactory::CreateBitmapRenderer(
    const wic::Bitmap& image_source,
    const RendererProperties& properties) {

    COMPtr<ID2D1RenderTarget> ptr;
    HRESULT hresult = Ptr()->CreateWicBitmapRenderTarget(
        image_source.Ptr().Inner(),
        properties.Inner(),
        ptr.Reset());

    ZAF_THROW_IF_COM_ERROR(hresult);
    return Renderer::FromPtr(std::move(ptr));
}


RectangleGeometry Direct2DFactory::CreateRectangleGeometry(const Rect& rect) {

    COMPtr<ID2D1RectangleGeometry> ptr;
    HRESULT hresult = Ptr()->CreateRectangleGeometry(rect.ToD2D1RECTF(), ptr.Reset());

    ZAF_THROW_IF_COM_ERROR(hresult);
    return RectangleGeometry::FromPtr(std::move(ptr));
}


RoundedRectangleGeometry Direct2DFactory::CreateRoundedRectangleGeometry(
    const RoundedRect& rounded_rect) {

    COMPtr<ID2D1RoundedRectangleGeometry> ptr;
    HRESULT hresult = Ptr()->CreateRoundedRectangleGeometry(
        rounded_rect.ToD2D1ROUNDEDRECT(),
        ptr.Reset());

    ZAF_THROW_IF_COM_ERROR(hresult);
    return RoundedRectangleGeometry::FromPtr(std::move(ptr));
}


EllipseGeometry Direct2DFactory::CreateEllipseGeometry(const Ellipse& ellipse) {

    COMPtr<ID2D1EllipseGeometry> ptr;
    HRESULT hresult = Ptr()->CreateEllipseGeometry(ellipse.ToD2D1ELLIPSE(), ptr.Reset());

    ZAF_THROW_IF_COM_ERROR(hresult);
    return EllipseGeometry::FromPtr(std::move(ptr));
}


PathGeometry Direct2DFactory::CreatePathGeometry() {

    COMPtr<ID2D1PathGeometry> ptr;
    HRESULT hresult = Ptr()->CreatePathGeometry(ptr.Reset());

    ZAF_THROW_IF_COM_ERROR(hresult);
    return PathGeometry::FromPtr(std::move(ptr));
}


TransformedGeometry Direct2DFactory::CreateTransformedGeometry(
    const Geometry& geometry,
    const TransformMatrix& transform_matrix) {

    COMPtr<ID2D1TransformedGeometry> ptr;
    HRESULT hresult = Ptr()->CreateTransformedGeometry(
        geometry.Ptr().Inner(),
        transform_matrix.ToD2D1MATRIX3X2F(),
        ptr.Reset());

    ZAF_THROW_IF_COM_ERROR(hresult);
    return TransformedGeometry::FromPtr(std::move(ptr));
}


StrokeStyle Direct2DFactory::CreateStrokeStyle(const StrokeStyleProperties& properties) {

    COMPtr<ID2D1StrokeStyle> ptr;
    HRESULT hresult = Ptr()->CreateStrokeStyle(
        properties.Inner(),
        properties.DashPattern().data(),
        static_cast<UINT32>(properties.DashPattern().size()),
        ptr.Reset());

    ZAF_THROW_IF_COM_ERROR(hresult);
    return StrokeStyle::FromPtr(std::move(ptr));
}

}
