#include <zaf/internal/paint_utility.h>
#include <zaf/control/clickable_control.h>
#include <zaf/control/textual_control.h>
#include <zaf/graphic/canvas/canvas.h>
#include <zaf/application.h>
#include <zaf/graphic/d2d/direct2d_factory.h>
#include <zaf/graphic/d2d/stroke_style_properties.h>
#include <zaf/internal/theme.h>

namespace zaf {
namespace internal {

void DrawTextWithIcon(
    Canvas& canvas,
    const TextualControl& control,
    dwrite::TextLayout& text_layout,
    const std::function<void(Canvas& canvas, const Rect& icon_rect)>& paint_icon_function) {

    auto content_rect = control.ContentRectInSelf();

    Rect text_rect = content_rect;
    float x_offset = IconSize + IconMargin;
    text_rect.position.x += x_offset;
    text_rect.size.width -= x_offset;

    if (text_rect.size.width <= 0) {
        return;
    }

    text_layout.SetMaxWidth(text_rect.size.width);
    text_layout.SetMaxHeight(text_rect.size.height);

    auto line_metrics = text_layout.GetLineMetrics();
    if (line_metrics.empty()) {
        return;
    }

    float icon_y = line_metrics.front().Height() - IconSize;
    if (icon_y != 0) {
        icon_y /= 2;
    }

    auto text_metrics = text_layout.GetMetrics();
    icon_y += text_metrics.Top() + content_rect.Top();

    Rect icon_rect(content_rect.Left(), icon_y, IconSize, IconSize);
    paint_icon_function(canvas, icon_rect);

    auto state_guard = canvas.PushState();
    state_guard.SetBrush(control.TextColor());
    canvas.DrawTextLayout(text_layout, text_rect.position);
    
    //Do not paint focus rectangle frame if there is no text at all.
    if (control.IsFocused() && text_metrics.Width() > 0 && text_metrics.Height() > 0 ) {

        Rect focus_rect;
        focus_rect.position.x = text_rect.position.x + text_metrics.Left();
        focus_rect.position.y = text_rect.position.y + text_metrics.Top();
        focus_rect.size = Size{ text_metrics.Width(), text_metrics.Height() };
        DrawFocusRectangleFrame(canvas, focus_rect);
    }
}


void DrawFocusRectangleFrame(Canvas& canvas, const Rect& rect) {

    d2d::StrokeStyleProperties stroke_properties;
    stroke_properties.SetDashStyle(d2d::DashStyle::Dot);
    stroke_properties.SetDashCap(d2d::LineCap::Square);
    auto stroke_style = zaf::App().Direct2DFactory().CreateStrokeStyle(stroke_properties);

    auto state_guard = canvas.PushState();
    state_guard.SetBrush(Color::Black());
    state_guard.SetStrokeWidth(1);
    state_guard.SetStrokeStyle(stroke_style);
    canvas.DrawRectangle(rect);
}


Color GetBoxBackgroundColor(const ClickableControl& control) {

    if (!control.IsEnabledInContext()) {
        return Color::FromRGB(internal::ControlBackgroundColorRGB);
    }

    if (control.IsPressed()) {
        return Color::FromRGB(internal::ButtonPressedBackgroundColorRGB);;
    }

    if (control.IsMouseOver()) {
        return Color::FromRGB(internal::ButtonMouseOverBackgroundColorRGB);
    }

    return Color::FromRGB(internal::ControlContentColorRGB);
}


Color GetBoxBorderColor(const ClickableControl& control) {

    if (!control.IsEnabledInContext()) {
        return Color::Gray();
    }

    if (control.IsPressed() ||
        control.IsMouseOver()) {
        return Color::FromRGB(internal::ButtonActivedBorderColorRGB);
    }

    return Color::Black();
}

}
}