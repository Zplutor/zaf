#include <zaf/graphic/wic/bitmap_decode_frame.h>
#include <zaf/base/windows/com/com_error.h>

namespace zaf::wic {

MetadataQueryReader BitmapDecodeFrame::GetMetadataQuerier() const {

    COMPtr<IWICMetadataQueryReader> ptr;
    HRESULT result = Ptr()->GetMetadataQueryReader(ptr.Reset());

    ZAF_THROW_IF_COM_ERROR(result);
    return MetadataQueryReader::FromPtr(std::move(ptr));
}

}