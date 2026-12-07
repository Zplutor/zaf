#include <zaf/graphic/wic/imaging_factory.h>
#include <zaf/application.h>
#include <zaf/base/error/precondition_error.h>
#include <zaf/base/windows/com_error.h>
#include <zaf/graphic/wic/stream.h>

namespace zaf::wic {

ImagingFactory& ImagingFactory::Instance() {
    return Application::Instance().ImagingFactory();
}


ImagingFactory ImagingFactory::FromPtr(COMPtr<IWICImagingFactory> ptr) {
    ZAF_EXPECT(ptr);
    return ImagingFactory{ std::move(ptr) };
}


ImagingFactory::ImagingFactory(COMPtr<IWICImagingFactory> ptr) noexcept : ptr_(std::move(ptr)) {

}


const COMPtr<IWICImagingFactory>& ImagingFactory::Ptr() const noexcept {
    return ptr_;
}


wic::Stream ImagingFactory::CreateStream() {

    COMPtr<IWICStream> ptr;
    HRESULT com_error = Ptr()->CreateStream(ptr.Reset());
    ZAF_THROW_IF_COM_ERROR(com_error);
    return wic::Stream::FromPtr(std::move(ptr));
}


BitmapDecoder ImagingFactory::CreateDecoderFromFile(
    const std::filesystem::path& file_path,
    const DecoderCreateOptions& options) {

    COMPtr<IWICBitmapDecoder> ptr;
    HRESULT result = Ptr()->CreateDecoderFromFilename(
        file_path.c_str(),
        nullptr,
        GENERIC_READ,
        static_cast<WICDecodeOptions>(options.decode_options),
        ptr.Reset());

    ZAF_THROW_IF_COM_ERROR(result);
    return BitmapDecoder::FromPtr(std::move(ptr));
}


BitmapDecoder ImagingFactory::CreateDecoderFromStream(
    const Stream& stream,
    const DecoderCreateOptions& options) {

    COMPtr<IWICBitmapDecoder> ptr;
    HRESULT com_error = Ptr()->CreateDecoderFromStream(
        stream.Ptr().Inner(),
        nullptr,
        static_cast<WICDecodeOptions>(options.decode_options),
        ptr.Reset());

    ZAF_THROW_IF_COM_ERROR(com_error);
    return BitmapDecoder::FromPtr(std::move(ptr));
}


Bitmap ImagingFactory::CreateBitmap(const Size& size, const BitmapCreateOptions& options) {

    COMPtr<IWICBitmap> ptr;
    HRESULT com_error = Ptr()->CreateBitmap(
        static_cast<UINT>(size.width),
        static_cast<UINT>(size.height),
        ToWICPixelFormatGUID(options.pixel_format),
        static_cast<WICBitmapCreateCacheOption>(options.cache_option),
        ptr.Reset());

    ZAF_THROW_IF_COM_ERROR(com_error);
    return Bitmap::FromPtr(std::move(ptr));
}


Bitmap ImagingFactory::CreateBitmapFromHBITMAP(
    HBITMAP bitmap,
    const BitmapCreateFromHBITMAPOptions& options) {

    COMPtr<IWICBitmap> ptr;
    HRESULT com_error = Ptr()->CreateBitmapFromHBITMAP(
        bitmap,
        options.palette,
        static_cast<WICBitmapAlphaChannelOption>(options.alpha_channel_option),
        ptr.Reset());

    ZAF_THROW_IF_COM_ERROR(com_error);
    return Bitmap::FromPtr(std::move(ptr));
}


BitmapScaler ImagingFactory::CreateBitmapScaler() {

    COMPtr<IWICBitmapScaler> ptr;
    HRESULT com_error = Ptr()->CreateBitmapScaler(ptr.Reset());
    ZAF_THROW_IF_COM_ERROR(com_error);
    return wic::BitmapScaler::FromPtr(std::move(ptr));
}


Palette ImagingFactory::CreatePalette() {

    COMPtr<IWICPalette> ptr;
    HRESULT com_error = Ptr()->CreatePalette(ptr.Reset());
    ZAF_THROW_IF_COM_ERROR(com_error);
    return Palette::FromPtr(std::move(ptr));
}

}
