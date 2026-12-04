#pragma once

#include <zaf/base/error/precondition_error.h>
#include <zaf/graphic/d2d/geometry.h>

namespace zaf::d2d {

class EllipseGeometry : public Geometry {
public:
    static EllipseGeometry FromPtr(COMPtr<ID2D1EllipseGeometry> ptr) {
        ZAF_EXPECT(ptr);
        return EllipseGeometry{ std::move(ptr) };
    }

protected:
    explicit EllipseGeometry(COMPtr<ID2D1EllipseGeometry> ptr) noexcept :
        Geometry(std::move(ptr)) { }
};

}