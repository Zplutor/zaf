#pragma once

#include <zaf/base/error/precondition_error.h>
#include <zaf/graphic/d2d/geometry.h>
#include <zaf/graphic/matrix.h>

namespace zaf::d2d {

/**
 Represents a geometry that has been transformed.

 You can create instances via GraphicFactory::CreateTransformedGeometry.
 */
class TransformedGeometry : public Geometry {
public:
    /**
     Construct the instance with specified handle.

     See also Geometry::Geometry.

     @pre
         inner is not null.

     @throw zaf::PreconditionError
         Thrown if the precondition is violated.
     */
    TransformedGeometry(COMPtr<ID2D1TransformedGeometry> inner) :
        Geometry(inner),
        inner_(std::move(inner)) {

        ZAF_EXPECT(inner_);
    }

    /**
     Get the source geometry of this transformed geometry.
     */
    std::shared_ptr<Geometry> GetSourceGeometry() const {
        COMPtr<ID2D1Geometry> inner;
        Inner()->GetSourceGeometry(inner.Reset());
        return std::make_shared<Geometry>(inner);
    }

    /**
     Get the matrix used to transform the source geometry.
     */
    TransformMatrix GetTransformMatrix() const {
        D2D1::Matrix3x2F matrix;
        Inner()->GetTransform(&matrix);
        return TransformMatrix::FromD2D1MATRIX3X2F(matrix);
    }

    const COMPtr<ID2D1TransformedGeometry>& Inner() const noexcept {
        return inner_;
    }

private:
    COMPtr<ID2D1TransformedGeometry> inner_;
};

}