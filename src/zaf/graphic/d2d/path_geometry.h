#pragma once

#include <memory>
#include <zaf/base/error/precondition_error.h>
#include <zaf/graphic/d2d/geometry.h>
#include <zaf/graphic/d2d/geometry_sink.h>

namespace zaf::d2d {

/**
Represents a complex shape that may be composed of arcs, curves, and lines.

You can create PathGeometry instances via Direct2DFactory::CreatePathGeometry().
*/
class PathGeometry : public Geometry {
public:
    /**
    Creates an instance with the specified COM pointer.

    @param ptr
        The COM pointer that the instance owns.

    @pre
        ptr is not null.

    @throw zaf::PreconditionError
        Thrown if the precondition is violated.
    */
    static PathGeometry FromPtr(COMPtr<ID2D1PathGeometry> ptr) {
        ZAF_EXPECT(ptr);
        return PathGeometry{ std::move(ptr) };
    }

    /**
    Gets the number of figures.

    @throw zaf::COMError
        Thrown if the operation fails.
    */
    std::size_t GetFigureCount() const;

    /**
    Gets the number of segments.

    @throw zaf::COMError
        Thrown if the operation fails.
    */
    std::size_t GetSegmentCount() const;

    /**
    Retrieves the geometry sink that is used to populate the path geometry with figures and 
    segments.

    @throw zaf::COMError
        Thrown if the operation fails.
    */
    GeometrySink Open();

    const COMPtr<ID2D1PathGeometry>& Ptr() const noexcept {
        return ptr_;
    }

protected:
    explicit PathGeometry(COMPtr<ID2D1PathGeometry> ptr) noexcept :
        Geometry(ptr),
        ptr_(std::move(ptr)) { }

private:
    COMPtr<ID2D1PathGeometry> ptr_;
};

}