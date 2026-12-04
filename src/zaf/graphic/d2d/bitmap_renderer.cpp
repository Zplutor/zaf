#include <zaf/graphic/d2d/bitmap_renderer.h>
#include <zaf/base/error/precondition_error.h>

namespace zaf::d2d {

BitmapRenderer BitmapRenderer::FromPtr(COMPtr<ID2D1BitmapRenderTarget> ptr) {
    ZAF_EXPECT(ptr);
    return BitmapRenderer{ std::move(ptr) };
}


BitmapRenderer::BitmapRenderer(COMPtr<ID2D1BitmapRenderTarget> ptr) noexcept :
    Renderer(ptr), 
    ptr_(std::move(ptr)) {

}


const COMPtr<ID2D1BitmapRenderTarget>& BitmapRenderer::Ptr() const noexcept {
    return ptr_;
}


RenderBitmap BitmapRenderer::GetBitmap() const {

    COMPtr<ID2D1Bitmap> inner;
    auto com_error = Ptr()->GetBitmap(inner.Reset());

    ZAF_THROW_IF_COM_ERROR(com_error);
    return RenderBitmap::FromPtr(std::move(inner));
}

}