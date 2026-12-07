#include <zaf/graphic/d2d/path_geometry.h>
#include <zaf/base/windows/com/com_error.h>
#include <zaf/graphic/d2d/geometry_sink.h>

namespace zaf::d2d {

std::size_t PathGeometry::GetFigureCount() const {

    UINT32 count = 0;
    HRESULT result = Ptr()->GetFigureCount(&count);

    ZAF_THROW_IF_COM_ERROR(result);
    return count;
}


std::size_t PathGeometry::GetSegmentCount() const {

    UINT32 count = 0;
    HRESULT result = Ptr()->GetSegmentCount(&count);

    ZAF_THROW_IF_COM_ERROR(result);
    return count;
}


GeometrySink PathGeometry::Open() {

    COMPtr<ID2D1GeometrySink> sink_inner;
    HRESULT result = Ptr()->Open(sink_inner.Reset());
    ZAF_THROW_IF_COM_ERROR(result);

    return GeometrySink::FromPtr(std::move(sink_inner));
}

}