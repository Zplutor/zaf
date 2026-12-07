#include "ui/avatar_view.h"
#include <zaf/graphic/canvas/canvas.h>
#include <zaf/application.h>
#include <zaf/graphic/d2d/direct2d_factory.h>

void AvatarView::Paint(zaf::Canvas& canvas, const zaf::Rect& dirty_rect) const {

    if (!image_source_) {
        return;
    }

    auto bitmap = canvas.Renderer().CreateBitmap(*image_source_);
    auto bitmap_brush = canvas.Renderer().CreateBitmapBrush(bitmap);

    zaf::RoundedRect rounded_rect;
    rounded_rect.rect = ContentRectInSelf();
    rounded_rect.x_radius = 4;
    rounded_rect.y_radius = 4;

    auto rounded_rect_geometry =
        zaf::App().Direct2DFactory().CreateRoundedRectangleGeometry(rounded_rect);

    auto state_guard = canvas.PushState();
    state_guard.SetBrush(bitmap_brush);
    canvas.FillGeometry(rounded_rect_geometry);
}