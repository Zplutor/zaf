#pragma once

#include <memory>
#include <zaf/base/direct2d.h>
#include <zaf/base/error/precondition_error.h>
#include <zaf/base/windows/com/com_ptr.h>
#include <zaf/base/windows/com/com_error.h>
#include <zaf/graphic/d2d/geometry_sink.h>

namespace zaf::d2d {

/**
 Represents a geometry resource.

 This is a base class of all concrete geometry.
 */
class Geometry {
public:
    /**
     Specifies the different methods by which two geometries can be combined.
     */
    enum class CombineMode {

        /**
         The two regions are combined by taking the union of both.
         */
        Union = D2D1_COMBINE_MODE_UNION,

        /**
         The two regions are combined by taking their intersection.
         */
        Intersect = D2D1_COMBINE_MODE_INTERSECT,

        /**
         The two regions are combined by taking the area that exists in 
         the first region but not the second and the area that exists in 
         the second region but not the first.
         */
        Xor = D2D1_COMBINE_MODE_XOR,

        /**
         The second region is excluded from the first.
         */
        Exclude = D2D1_COMBINE_MODE_EXCLUDE,
    };

public:
    /**
     Combine two specified geometries.

     @param geometry1
        The first geometry.

     @param geometry2
        The second geometry.

     @param combine_mode
        A value indicating how to combine the two geometires.

     @param sink
        A geometry sink that stores the combine result.
     */
    static void Combine(
        const Geometry& geometry1,
        const Geometry& geometry2,
        CombineMode combine_mode,
        const GeometrySink& sink) {

        HRESULT result = geometry1.Ptr()->CombineWithGeometry(
            geometry2.Ptr().Inner(),
            static_cast<D2D1_COMBINE_MODE>(combine_mode),
            nullptr,
            sink.Ptr().Inner());

        ZAF_THROW_IF_COM_ERROR(result);
    }

public:
    static Geometry FromPtr(COMPtr<ID2D1Geometry> ptr) {
        ZAF_EXPECT(ptr);
        return Geometry{ std::move(ptr) };
    }

    virtual ~Geometry() = default;

    const COMPtr<ID2D1Geometry>& Ptr() const noexcept {
        return ptr_;
    }

protected:
    explicit Geometry(COMPtr<ID2D1Geometry> ptr) noexcept : ptr_(std::move(ptr)) { }

private:
    COMPtr<ID2D1Geometry> ptr_;
};

}