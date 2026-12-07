#pragma once

#include <wincodec.h>
#include <memory>
#include <zaf/base/error/precondition_error.h>
#include <zaf/base/windows/com/com_ptr.h>
#include <zaf/graphic/wic/container_format.h>
#include <zaf/graphic/wic/bitmap_decode_frame.h>
#include <zaf/graphic/wic/metadata_query_reader.h>

namespace zaf::wic {

class Palette;

class BitmapDecoder {
public:
    static BitmapDecoder FromPtr(COMPtr<IWICBitmapDecoder> ptr) {
        ZAF_EXPECT(ptr);
        return BitmapDecoder{ std::move(ptr) };
    }

    const COMPtr<IWICBitmapDecoder>& Ptr() const noexcept {
        return ptr_;
    }

    ContainerFormat GetContainerFormat() const;

    void CopyPalette(Palette& palette) const;

    std::size_t GetFrameCount() const;

    BitmapDecodeFrame GetFrame(std::size_t index) const;

    MetadataQueryReader GetMetadataQuerier() const;

protected:
    explicit BitmapDecoder(COMPtr<IWICBitmapDecoder> ptr) noexcept : ptr_(std::move(ptr)) { }

private:
    COMPtr<IWICBitmapDecoder> ptr_;
};

}