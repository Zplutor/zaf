#pragma once

#include <zaf/base/error/precondition_error.h>
#include <zaf/graphic/d2d/geometry.h>
#include <zaf/graphic/matrix.h>

namespace zaf::d2d {

/**
 Represents a geometry that has been transformed.

 You can create instances via Direct2DFactory::CreateTransformedGeometry.
 */
class TransformedGeometry : public Geometry {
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
    static TransformedGeometry FromPtr(COMPtr<ID2D1TransformedGeometry> ptr) {
        ZAF_EXPECT(ptr);
        return TransformedGeometry{ std::move(ptr) };
    }

    /**
     Get the source geometry of this transformed geometry.
     */
    std::shared_ptr<Geometry> GetSourceGeometry() const {
        COMPtr<ID2D1Geometry> inner;
        Ptr()->GetSourceGeometry(inner.Reset());
        return std::make_shared<Geometry>(Geometry::FromPtr(std::move(inner)));
    }

    /**
     Get the matrix used to transform the source geometry.
     */
    TransformMatrix GetTransformMatrix() const {
        D2D1::Matrix3x2F matrix;
        Ptr()->GetTransform(&matrix);
        return TransformMatrix::FromD2D1MATRIX3X2F(matrix);
    }

    const COMPtr<ID2D1TransformedGeometry>& Ptr() const noexcept {
        return ptr_;
    }

protected:
    explicit TransformedGeometry(COMPtr<ID2D1TransformedGeometry> ptr) noexcept :
        Geometry(ptr),
        ptr_(std::move(ptr)) { }

private:
    COMPtr<ID2D1TransformedGeometry> ptr_;
};

}