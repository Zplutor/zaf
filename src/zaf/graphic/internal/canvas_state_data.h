#pragma once

#include <optional>
#include <zaf/graphic/canvas/pixel_snap_mode.h>
#include <zaf/graphic/d2d/brush.h>
#include <zaf/graphic/d2d/stroke_style.h>

namespace zaf::internal {

class CanvasStateData {
public:
    explicit CanvasStateData(d2d::Brush initial_brush) noexcept :
        brush(std::move(initial_brush)) { }

    PixelSnapMode pixel_snap_mode{ PixelSnapMode::Snap };
    d2d::Brush brush;
    float stroke_width{ 1.f };
    std::optional<d2d::StrokeStyle> stroke_style;
};

}