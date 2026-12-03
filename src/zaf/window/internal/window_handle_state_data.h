#pragma once

#include <optional>
#include <variant>
#include <zaf/base/non_copyable.h>
#include <zaf/graphic/d2d/window_renderer.h>
#include <zaf/rx/subject/single_subject.h>

namespace zaf {
class Control;
class InspectorWindow;
class TooltipWindow;
}

namespace zaf::internal {

enum class TrackMouseMode {
    None,
    ClientArea,
    NonClientArea,
};

class WindowHandleStateData : zaf::NonCopyable {
public:
    WindowHandleStateData() noexcept = default;

    WindowHandleStateData(WindowHandleStateData&&) noexcept = default;
    WindowHandleStateData& operator=(WindowHandleStateData&&) noexcept = default;

    HWND handle{};

    std::optional<d2d::WindowRenderer> renderer;
    bool is_painting{};

    bool is_sizing_or_moving{};
    std::optional<rx::SingleSubject<std::monostate>> exit_sizing_or_moving_subject;

    bool is_handling_dpi_changed{};

    TrackMouseMode track_mouse_mode{ TrackMouseMode::None };
    std::shared_ptr<Control> mouse_over_control;
    std::shared_ptr<Control> mouse_capture_control;

    std::shared_ptr<TooltipWindow> tooltip_window;

    std::weak_ptr<InspectorWindow> inspector_window;
    std::shared_ptr<Control> highlight_control;
    bool is_selecting_inspector_control{};
};

}