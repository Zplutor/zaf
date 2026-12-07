#pragma once

#include <zaf/base/direct2d.h>
#include <zaf/base/error/precondition_error.h>
#include <zaf/base/windows/com/com_ptr.h>
#include <zaf/graphic/size.h>

namespace zaf::d2d {

class Layer {
public:
    static Layer FromPtr(COMPtr<ID2D1Layer> ptr) {
        ZAF_EXPECT(ptr);
        return Layer{ std::move(ptr) };
    }

    const COMPtr<ID2D1Layer>& Ptr() const noexcept {
        return ptr_;
    }

    const Size GetSize() const {
        return Size::FromD2D1SIZEF(Ptr()->GetSize());
    }

protected:
    explicit Layer(COMPtr<ID2D1Layer> ptr) noexcept : ptr_(std::move(ptr)) { }

private:
    COMPtr<ID2D1Layer> ptr_;
};

}