#pragma once

#include <wincodec.h>
#include <filesystem>
#include <zaf/base/windows/com_ptr.h>
#include <zaf/graphic/wic/bitmap.h>
#include <zaf/graphic/wic/bitmap_decoder.h>
#include <zaf/graphic/wic/bitmap_scaler.h>
#include <zaf/graphic/wic/palette.h>
#include <zaf/graphic/wic/pixel_format.h>
#include <zaf/graphic/wic/stream.h>

namespace zaf {
class Application;
}

namespace zaf::wic {

enum class DecodeOptions {
    MetadataCacheOnDemand = WICDecodeMetadataCacheOnDemand,
    MetadataCacheOnLoad = WICDecodeMetadataCacheOnLoad,
};

class DecoderCreateOptions {
public:
    DecodeOptions decode_options{ DecodeOptions::MetadataCacheOnDemand };
};


enum class BitmapCacheOption {
    NoCache = WICBitmapNoCache,
    CacheOnDemand = WICBitmapCacheOnDemand,
    CacheOnLoad = WICBitmapCacheOnLoad,
};

class BitmapCreateOptions {
public:
    //TODO: Which format should be the default value?
    PixelFormat pixel_format{ PixelFormat::BGR32 };
    BitmapCacheOption cache_option{ BitmapCacheOption::CacheOnDemand };
};


enum class BitmapAlphaChannelOption {
    UseAlpha = WICBitmapUseAlpha,
    UsePremultipliedAlpha = WICBitmapUsePremultipliedAlpha,
    IgnoreAlpha = WICBitmapIgnoreAlpha,
};

class BitmapCreateFromHBITMAPOptions {
public:
    HPALETTE palette{};
    BitmapAlphaChannelOption alpha_channel_option{ BitmapAlphaChannelOption::UseAlpha };
};


class ImagingFactory {
public:
    static ImagingFactory& Instance();

    static ImagingFactory FromPtr(COMPtr<IWICImagingFactory> ptr);

public:
    const COMPtr<IWICImagingFactory>& Ptr() const noexcept;

    wic::Stream CreateStream();

    BitmapDecoder CreateDecoderFromFile(
        const std::filesystem::path& file_path,
        const DecoderCreateOptions& options = {});

    BitmapDecoder CreateDecoderFromStream(
        const Stream& image_stream,
        const DecoderCreateOptions& options = {});

    Bitmap CreateBitmap(const Size& size, const BitmapCreateOptions& options = {});

    Bitmap CreateBitmapFromHBITMAP(
        HBITMAP bitmap,
        const BitmapCreateFromHBITMAPOptions& options = {});

    BitmapScaler CreateBitmapScaler();

    Palette CreatePalette();

protected:
    explicit ImagingFactory(COMPtr<IWICImagingFactory> ptr) noexcept;

private:
    COMPtr<IWICImagingFactory> ptr_;

    friend class zaf::Application;
};

}
