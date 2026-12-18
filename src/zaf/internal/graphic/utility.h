#pragma once

#include <zaf/base/windows/com/stream/stream.h>
#include <zaf/graphic/wic/bitmap_decoder.h>

namespace zaf::internal {

wic::BitmapDecoder CreateBitmapDecoderFromSteam(const Stream& stream);

}