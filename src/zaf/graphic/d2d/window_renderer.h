#pragma once

#include <zaf/graphic/d2d/renderer.h>

namespace zaf::d2d {

class WindowRenderer : public Renderer {
public:
    static WindowRenderer FromPtr(COMPtr<ID2D1HwndRenderTarget> ptr);

public:
    void Resize(const Size& size);

    const COMPtr<ID2D1HwndRenderTarget>& Ptr() const noexcept;

protected:
    explicit WindowRenderer(COMPtr<ID2D1HwndRenderTarget> ptr) noexcept;

private:
    COMPtr<ID2D1HwndRenderTarget> ptr_;
};

}