#pragma once

#include <wincodec.h>
#include <cstdint>
#include <zaf/base/error/precondition_error.h>
#include <zaf/base/windows/com_ptr.h>
#include <zaf/graphic/rect.h>

namespace zaf::wic {

class Palette;

class BitmapSource {
public:
    explicit BitmapSource(COMPtr<IWICBitmapSource> ptr) : ptr_(std::move(ptr)) {
        ZAF_EXPECT(ptr_);
    }

    virtual ~BitmapSource() = default;

    const COMPtr<IWICBitmapSource>& Ptr() const noexcept {
        return ptr_;
    }

    Size GetSize() const;

    std::pair<double, double> GetResolution() const;

    void CopyPixels(
        const Rect& rect,
        std::uint32_t stride, 
        std::size_t buffer_size, 
        std::uint8_t* buffer) const;

    void CopyPalette(Palette& palette) const;

private:
    COMPtr<IWICBitmapSource> ptr_;
};

}