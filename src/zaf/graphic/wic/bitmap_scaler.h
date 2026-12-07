#pragma once

#include <wincodec.h>
#include <zaf/base/error/precondition_error.h>
#include <zaf/base/windows/com/com_error.h>
#include <zaf/graphic/wic/bitmap_source.h>

namespace zaf::wic {

class BitmapSource;

enum class ImageInterpolationMode {
    NearestNeighbor = WICBitmapInterpolationModeNearestNeighbor,
    Linear = WICBitmapInterpolationModeLinear,
    Cubic = WICBitmapInterpolationModeCubic,
    Fant = WICBitmapInterpolationModeFant,
    //HighQualityCubic = WICBitmapInterpolationModeHighQualityCubic,
};

class BitmapScaler : public BitmapSource {
public:
    static BitmapScaler FromPtr(COMPtr<IWICBitmapScaler> ptr) {
        ZAF_EXPECT(ptr);
        return BitmapScaler{ std::move(ptr) };
    }

    void Initialize(
        const BitmapSource& image_source, 
        const Size& size, 
        ImageInterpolationMode interpolation_mode) {

        HRESULT com_error = Ptr()->Initialize(
            image_source.Ptr().Inner(),
            static_cast<UINT>(size.width), 
            static_cast<UINT>(size.height),
            static_cast<WICBitmapInterpolationMode>(interpolation_mode));

        ZAF_THROW_IF_COM_ERROR(com_error);
    }

    const COMPtr<IWICBitmapScaler>& Ptr() const noexcept {
        return ptr_;
    }

protected:
    explicit BitmapScaler(COMPtr<IWICBitmapScaler> ptr) noexcept :
        BitmapSource(ptr),
        ptr_(std::move(ptr)) { }

private:
    COMPtr<IWICBitmapScaler> ptr_;
};

}