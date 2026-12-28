#include <zaf/base/windows/com/data_transfer/format_etc.h>

namespace zaf {

FormatEtc::FormatEtc() noexcept {

    inner_.cfFormat = static_cast<CLIPFORMAT>(ClipboardFormat::Indeterminate);
    inner_.tymed = static_cast<DWORD>(StorageMediumType::Null);
    inner_.dwAspect = DVASPECT_CONTENT;
    inner_.lindex = -1;
    inner_.ptd = nullptr;
}


FormatEtc::FormatEtc(ClipboardFormat format) noexcept : 
    FormatEtc(format, StorageMediumType::GlobalMem) {

}


FormatEtc::FormatEtc(ClipboardFormat format, StorageMediumType medium_type) noexcept : 
    FormatEtc() {

    SetFormatType(format);
    SetMediumTypes({ medium_type });
}


FormatEtc::FormatEtc(const FORMATETC& inner) noexcept : inner_(inner) {

}


ClipboardFormat FormatEtc::FormatType() const noexcept {
    return ClipboardFormat{ inner_.cfFormat };
}


void FormatEtc::SetFormatType(ClipboardFormat format) noexcept {
    inner_.cfFormat = static_cast<CLIPFORMAT>(format);
}


DataAspect FormatEtc::Aspect() const noexcept {
    return static_cast<DataAspect>(inner_.dwAspect);
}


void FormatEtc::SetAspect(DataAspect aspect) noexcept {
    inner_.dwAspect = static_cast<DWORD>(aspect);
}


int FormatEtc::AspectIndex() const noexcept {
    return static_cast<int>(inner_.lindex);
}


void FormatEtc::SetAspectIndex(int index) noexcept {
    inner_.lindex = static_cast<LONG>(index);
}


StorageMediumTypeSet FormatEtc::MediumTypes() const noexcept {
    return StorageMediumTypeSet{ inner_.tymed };
}


void FormatEtc::SetMediumTypes(StorageMediumTypeSet medium_types) noexcept {
    inner_.tymed = static_cast<DWORD>(medium_types);
}


const FORMATETC& FormatEtc::Inner() const noexcept {
    return inner_;
}


bool FormatEtc::HasSameFormatAs(const FormatEtc& other) const noexcept {
    return HasSameFormatAs(other.Inner());
}


bool FormatEtc::HasSameFormatAs(const FORMATETC& other) const noexcept {
    return
        (static_cast<CLIPFORMAT>(FormatType()) == other.cfFormat) &&
        (static_cast<DWORD>(Aspect()) == other.dwAspect) &&
        (AspectIndex() == other.lindex);
}


bool FormatEtc::IsCompatibleWith(const FormatEtc& other) const noexcept {
    return IsCompatibleWith(other.Inner());
}


bool FormatEtc::IsCompatibleWith(const FORMATETC& other) const noexcept {

    if (!HasSameFormatAs(other)) {
        return false;
    }

    return MediumTypes().Intersects(StorageMediumTypeSet{ other.tymed });
}

}
