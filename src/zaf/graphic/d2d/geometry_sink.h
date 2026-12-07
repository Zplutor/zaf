#pragma once

#include <vector>
#include <zaf/base/direct2d.h>
#include <zaf/base/error/precondition_error.h>
#include <zaf/base/windows/com/com_ptr.h>
#include <zaf/base/windows/com/com_error.h>
#include <zaf/base/flags_enum.h>
#include <zaf/graphic/d2d/arc_segment.h>
#include <zaf/graphic/point.h>

namespace zaf::d2d {
    
/**
Describes a geometric path that can contain lines, arcs, cubic Bezier curves, and quadratic Bezier
curves.
*/
class GeometrySink {
public:
    /**
     Specifies how the intersecting areas of geometries or figures are combined
     to form the area of the composite geometry.
     */
    enum class FillMode {

        /**
         Determines whether a point is in the fill region by drawing a ray from
         that point to infinity in any direction, and then counting the number of
         path segments within the given shape that the ray crosses. If this number 
         is odd, the point is in the fill region; if even, the point is outside
         the fill region.
         */
        Alternate = D2D1_FILL_MODE_ALTERNATE,

        /**
         Determines whether a point is in the fill region of the path by drawing
         a ray from that point to infinity in any direction, and then examining the
         places where a segment of the shape crosses the ray. Starting with a count
         of zero, add one each time a segment crosses the ray from left to right and
         subtract one each time a path segment crosses the ray from right to left,
         as long as left and right are seen from the perspective of the ray. After 
         counting the crossings, if the result is zero, then the point is outside the 
         path. Otherwise, it is inside the path.
         */
        Winding = D2D1_FILL_MODE_WINDING,
    };

    /**
     Indicates whether a segment should be stroked and whether the join between this 
     segment and the previous one should be smooth.

     This enumeration allows a bitwise combination of its member values.
     */
    enum class SegmentFlag {

        /**
         The segment is joined as specified by the Stroke class, and it is stroked.
         */
        None = D2D1_PATH_SEGMENT_NONE,

        /**
         The segment is not stroked.
         */
        ForceUnstroked = D2D1_PATH_SEGMENT_FORCE_UNSTROKED,

        /**
         The segment is always joined with the one preceding it using a round line join,
         regardless of which Stroke::LineJoin enumeration is specified by the Stroke class.
         If this segment is the first segment and the figure is closed, a round line join
         is used to connect the closing segment with the first segment. If the figure is not
         closed, this setting has no effect on the first segment of the figure. If GeometrySink::SetSegmentFlags
         is called just before GeometrySink::EndFigure, the join between the closing segment
         and the last explicitly specified segment is affected.
         */
        ForceRoundLineJoin = D2D1_PATH_SEGMENT_FORCE_ROUND_LINE_JOIN,
    };

    /**
     Indicates whether a specific figure is filled or hollow.
     */
    enum class BeginFigureOption {

        /**
         Indicates the figure will be filled.
         */
        Fill = D2D1_FIGURE_BEGIN_FILLED,

        /**
         Indicates the figure will not be filled and will only consist of an outline.
         Moreover, the bounds of a hollow figure are zero. This value should be used 
         for stroking, or for other geometry operations.
         */
        Hollow = D2D1_FIGURE_BEGIN_HOLLOW,
    };

    /**
     Indicates whether a specific figure is open or closed.
     */
    enum class EndFigureOption {

        /**
         The figure is open.
         */
        Open = D2D1_FIGURE_END_OPEN,

        /**
         The figure is closed.
         */
        Close = D2D1_FIGURE_END_CLOSED,
    };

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
    static GeometrySink FromPtr(COMPtr<ID2D1GeometrySink> ptr) {
        ZAF_EXPECT(ptr);
        return GeometrySink{ std::move(ptr) };
    }

    const COMPtr<ID2D1GeometrySink>& Ptr() const noexcept {
        return ptr_;
    }

    /**
     Specifies the method used to determine which points are inside the geometry
     described by this geometry sink and which points are outside.

     The fill mode defaults to FillMode::Alternate. To set the fill mode, call SetFillMode
     before the first call to BeginFigure. Not doing will put the geometry sink in an error 
     state.
     */
    void SetFillMode(FillMode fill_mode) {
        Ptr()->SetFillMode(static_cast<D2D1_FILL_MODE>(fill_mode));
    }

    /**
     Specifies stroke and join options to be applied to new segments added to the geometry sink.

     After this method is called, the specified segment flags are applied to each segment subsequently
     added to the sink. The segment flags are applied to every additional segment until this method
     is called again and a different set of segment flags is specified.
     */
    void SetSegmentFlag(SegmentFlag flag) {
        Ptr()->SetSegmentFlags(static_cast<D2D1_PATH_SEGMENT>(flag));
    }

    /**
     Starts a new figure at the specified point.

     @param start_position
         The point at which to begin the new figure.

     @param option
         Whether the new figure should be hollow or filled.
     */
    void BeginFigure(const Point& start_position, BeginFigureOption option);

    /**
     Ends the current figure; optionally, closes it.

     @param
         A value that indicates whether the current figure is closed. If the figure is closed,
         a line is drawn between the current point and the start point specified by BeginFigure.

     Calling this method without a matching call to BeginFigure places the geometry sink in an
     error state; subsequent calls are ignored, and the overall failure will be returned when 
     the Close method is called.
     */
    void EndFigure(EndFigureOption option) {
        Ptr()->EndFigure(static_cast<D2D1_FIGURE_END>(option));
    }

    /**
     Creates a line segment between the current point and the specified end point and adds it 
     to the geometry sink.

     @param end_point
         The end point of the line to draw.   
     */
    void AddLine(const Point& end_point);

    /**
     Creates a sequence of lines using the specified points and adds them to the geometry sink.

     @param
        An array of one or more points that describe the lines to draw. A line is drawn from the
        geometry sink's current point (the end point of the last segment drawn or the location 
        specified by BeginFigure) to the first point in the array. if the array contains additional
        points, a line is drawn from the first point to the second point in the array, from the 
        second point to the third point, and so on.
     */
    void AddLines(const std::vector<Point>& points);

    void AddArc(const ArcSegment& arc_segment);

    /**
    Creates a cubic Bezier curve between the current point and the specified end point.

    @param control_point1
        The first control point of the cubic Bezier curve.

    @param control_point2
        The second control point of the cubic Bezier curve.

    @param end_point
        The end point of the cubic Bezier curve.
    */
    void AddCubicBezier(
        const Point& control_point1,
        const Point& control_point2, 
        const Point& end_point) noexcept;

    /**
     Closes the geometry sink, indicates whether it is in an error state, and resets the sink's 
     error state.

     Do not close the geometry sink while a figure is still in progress; doing so puts the geometry
     sink in an error state. For the close operation to be successful, there must be one EndFigure
     call for each call to BeginFigure.
     */
    void Close() {
        HRESULT result = Ptr()->Close();
        ZAF_THROW_IF_COM_ERROR(result);
    }

protected:
    explicit GeometrySink(COMPtr<ID2D1GeometrySink> ptr) noexcept : ptr_(std::move(ptr)) { }

private:
    COMPtr<ID2D1GeometrySink> ptr_;
};

ZAF_ENABLE_FLAGS_ENUM(GeometrySink::SegmentFlag);

}