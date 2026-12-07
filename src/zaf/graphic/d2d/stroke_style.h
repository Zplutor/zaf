#pragma once

#include <vector>
#include <zaf/base/error/precondition_error.h>
#include <zaf/base/windows/com/com_ptr.h>
#include <zaf/graphic/d2d/dash_style.h>
#include <zaf/graphic/d2d/line_cap.h>
#include <zaf/graphic/d2d/line_join.h>

namespace zaf::d2d {

class StrokeStyle {
public:
    static StrokeStyle FromPtr(COMPtr<ID2D1StrokeStyle> ptr) {
        ZAF_EXPECT(ptr);
        return StrokeStyle{ std::move(ptr) };
    }

    const COMPtr<ID2D1StrokeStyle>& Ptr() const noexcept {
        return ptr_;
    }

    LineCap GetStartCap() const {
        return static_cast<LineCap>(Ptr()->GetStartCap());
    }

    LineCap GetEndCap() const {
        return static_cast<LineCap>(Ptr()->GetEndCap());
    }

    LineCap GetDashCap() const {
        return static_cast<LineCap>(Ptr()->GetDashCap());
    }

    LineJoin GetLineJoin() const {
        return static_cast<LineJoin>(Ptr()->GetLineJoin());
    }

    float GetMiterLimit() const {
        return Ptr()->GetMiterLimit();
    }

    DashStyle GetDashStyle() const {
        return static_cast<DashStyle>(Ptr()->GetDashStyle());
    }

    float GetDashOffset() const {
        return Ptr()->GetDashOffset();
    }

    std::vector<float> GetDashPattern() const {

        auto count = Ptr()->GetDashesCount();

        std::vector<float> dash_pattern(count);
        Ptr()->GetDashes(dash_pattern.data(), count);
        return dash_pattern;
    }

protected:
    explicit StrokeStyle(COMPtr<ID2D1StrokeStyle> ptr) noexcept : ptr_(std::move(ptr)) { }

private:
    COMPtr<ID2D1StrokeStyle> ptr_;
};

}