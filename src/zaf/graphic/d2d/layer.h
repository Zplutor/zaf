#pragma once

#include <zaf/base/direct2d.h>
#include <zaf/base/error/precondition_error.h>
#include <zaf/base/windows/com_ptr.h>
#include <zaf/graphic/size.h>

namespace zaf::d2d {

class Layer {
public:
    explicit Layer(COMPtr<ID2D1Layer> ptr) : ptr_(std::move(ptr)) {
        ZAF_EXPECT(ptr_);
    }

    const COMPtr<ID2D1Layer>& Ptr() const noexcept {
        return ptr_;
    }

    const Size GetSize() const {
        return Size::FromD2D1SIZEF(Ptr()->GetSize());
    }

private:
    COMPtr<ID2D1Layer> ptr_;
};

}