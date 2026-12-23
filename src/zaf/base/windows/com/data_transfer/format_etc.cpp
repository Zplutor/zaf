#include <zaf/base/windows/com/data_transfer/format_etc.h>

namespace zaf {
namespace {

bool AreFORMATETCsEqual(const FORMATETC& format1, const FORMATETC& format2) {
    return
        (format1.cfFormat == format2.cfFormat) &&
        (format1.tymed == format2.tymed) &&
        (format1.dwAspect == format2.dwAspect) &&
        (format1.lindex == format2.lindex) &&
        (format1.ptd == format2.ptd);
}

}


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

    SetFormat(format);
    SetMediumTypes({ medium_type });
}


FormatEtc::FormatEtc(const FORMATETC& inner) noexcept : inner_(inner) {

}


ClipboardFormat FormatEtc::Format() const noexcept {
    return ClipboardFormat{ inner_.cfFormat };
}


void FormatEtc::SetFormat(ClipboardFormat format) noexcept {
    inner_.cfFormat = static_cast<CLIPFORMAT>(format);
}


StorageMediumTypeSet FormatEtc::MediumTypes() const noexcept {
    return StorageMediumTypeSet{ inner_.tymed };
}


void FormatEtc::SetMediumTypes(StorageMediumTypeSet medium_types) noexcept {
    inner_.tymed = static_cast<DWORD>(medium_types);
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


const FORMATETC& FormatEtc::Inner() const noexcept {
    return inner_;
}


bool FormatEtc::Equals(const FORMATETC& format_etc) const noexcept {
    return AreFORMATETCsEqual(inner_, format_etc);
}


bool operator==(const FormatEtc& format1, const FormatEtc& format2) noexcept {
    return AreFORMATETCsEqual(format1.inner_, format2.inner_);
}


std::strong_ordering operator<=>(const FormatEtc& format1, const FormatEtc& format2) noexcept {

    const auto& inner1 = format1.inner_;
    auto tie1 = std::tie(
        inner1.cfFormat, 
        inner1.tymed,
        inner1.dwAspect,
        inner1.lindex,
        inner1.ptd);

    const auto& inner2 = format2.inner_;
    auto tie2 = std::tie(
        inner2.cfFormat,
        inner2.tymed,
        inner2.dwAspect,
        inner2.lindex,
        inner2.ptd);

    return tie1 <=> tie2;
}

}
