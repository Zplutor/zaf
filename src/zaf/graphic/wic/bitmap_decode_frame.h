#pragma once

#include <wincodec.h>
#include <zaf/base/error/precondition_error.h>
#include <zaf/graphic/wic/metadata_query_reader.h>
#include <zaf/graphic/wic/bitmap_source.h>

namespace zaf::wic {

class BitmapDecodeFrame : public BitmapSource {
public:
    static BitmapDecodeFrame FromPtr(COMPtr<IWICBitmapFrameDecode> ptr) {
        ZAF_EXPECT(ptr);
        return BitmapDecodeFrame{ std::move(ptr) };
    }

    MetadataQueryReader GetMetadataQuerier() const;

    const COMPtr<IWICBitmapFrameDecode>& Ptr() const noexcept {
        return ptr_;
    }

protected:
    explicit BitmapDecodeFrame(COMPtr<IWICBitmapFrameDecode> ptr) noexcept :
        BitmapSource(ptr),
        ptr_(std::move(ptr)) { }

private:
    COMPtr<IWICBitmapFrameDecode> ptr_;
};

}