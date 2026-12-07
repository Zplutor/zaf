#include <zaf/internal/graphic/utility.h>
#include <zaf/application.h>
#include <zaf/graphic/wic/imaging_factory.h>

namespace zaf::internal {

wic::BitmapDecoder CreateBitmapDecoderFromSteam(const Stream& stream) {

    auto wic_stream = zaf::App().ImagingFactory().CreateStream();
    wic_stream.InitializeFromStream(stream);

    return zaf::App().ImagingFactory().CreateDecoderFromStream(wic_stream);
}

}