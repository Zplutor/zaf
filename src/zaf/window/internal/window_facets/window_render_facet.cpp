#include <zaf/window/internal/window_facets/window_render_facet.h>
#include <zaf/base/auto_reset.h>
#include <zaf/window/internal/window_facets/window_inspect_facet.h>
#include <zaf/window/internal/window_facets/window_lifecycle_facet.h>
#include <zaf/control/control.h>
#include <zaf/graphic/canvas/canvas.h>
#include <zaf/graphic/dpi.h>
#include <zaf/application.h>
#include <zaf/graphic/d2d/direct2d_factory.h>
#include <zaf/graphic/pixel_snapping.h>
#include <zaf/internal/theme.h>
#include <zaf/window/window.h>

namespace zaf::internal {

WindowRenderFacet::WindowRenderFacet(Window& window) noexcept : window_(window) {

}


void WindowRenderFacet::CreateRenderer() {

    window_.lifecycle_facet_->HandleStateData().renderer =
        zaf::App().Direct2DFactory().CreateWindowRenderer(window_.Handle());
}


void WindowRenderFacet::HandleWMPAINT() {

    auto& handle_state_data = window_.lifecycle_facet_->HandleStateData();
    auto auto_reset = MakeAutoReset(handle_state_data.is_painting, true);

    auto handle = window_.Handle();

    zaf::Rect dirty_rect;
    RECT win32_rect{};
    if (GetUpdateRect(handle, &win32_rect, TRUE)) {
        dirty_rect = ToDIPs(Rect::FromRECT(win32_rect), window_.DPI());
    }
    else {
        dirty_rect = window_.RootControl()->Rect();
    }

    //The update rect must be validated before painting.
    //Because some controls may call NeedRepaint while it is painting,
    //and this may fails if there is an invalidated update rect.
    ValidateRect(handle, nullptr);

    auto& renderer = handle_state_data.renderer;
    renderer->BeginDraw();
    Canvas canvas(*renderer);
    {
        auto layer_guard = canvas.PushRegion(window_.RootControl()->Rect(), dirty_rect);

        //Paint window background color first.
        {
            auto state_guard = canvas.PushState();
            state_guard.SetBrush(Color::FromRGB(internal::ControlBackgroundColorRGB));
            canvas.FillRectangle(dirty_rect);
        }

        window_.RootControl()->Repaint(canvas, dirty_rect);

        window_.inspect_facet_->PaintInspectedControl(canvas, dirty_rect);
    }

    try {
        renderer->EndDraw();
    }
    catch (const COMError& error) {
        if (error.code() == COMError::MakeCode(D2DERR_RECREATE_TARGET)) {
            RecreateRenderer();
        }
    }
}


void WindowRenderFacet::RecreateRenderer() {

    window_.RootControl()->ReleaseRendererResources();
    CreateRenderer();
}


void WindowRenderFacet::RequestRepaint() noexcept {
    RequestRepaint(window_.ContentRect());
}


void WindowRenderFacet::RequestRepaint(const zaf::Rect& rect) noexcept {

    auto handle_state = window_.HandleState();
    if (handle_state == WindowHandleState::Creating ||
        handle_state == WindowHandleState::Created ||
        handle_state == WindowHandleState::Destroying) {
        
        // It is not allowed to request another repaint when it is painting, as it will cause 
        // infinite repainting.
        if (window_.lifecycle_facet_->HandleStateData().is_painting) {
            return;
        }

        RECT win32_rect = SnapAndTransformToPixels(rect, window_.DPI()).ToRECT();
        InvalidateRect(window_.Handle(), &win32_rect, FALSE);
    }
}


void WindowRenderFacet::RepaintIfNeeded() noexcept {

    auto handle_state = window_.HandleState();
    if (handle_state == WindowHandleState::Creating ||
        handle_state == WindowHandleState::Created ||
        handle_state == WindowHandleState::Destroying) {

        UpdateWindow(window_.Handle());
    }
}

}