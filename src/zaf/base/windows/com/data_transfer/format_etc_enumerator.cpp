#include <zaf/base/windows/com/data_transfer/format_etc_enumerator.h>
#include <zaf/base/error/precondition_error.h>
#include <zaf/base/windows/com/com_error.h>

namespace zaf {

FormatEtcEnumerator FormatEtcEnumerator::FromPtr(COMPtr<IEnumFORMATETC> ptr) {
    ZAF_EXPECT(ptr);
    return FormatEtcEnumerator{ std::move(ptr) };
}


const COMPtr<IEnumFORMATETC>& FormatEtcEnumerator::Ptr() const noexcept {
    return ptr_;
}


FormatEtcEnumerator::FormatEtcEnumerator(COMPtr<IEnumFORMATETC> ptr) noexcept : 
    ptr_(std::move(ptr)) {

}


std::optional<FormatEtc> FormatEtcEnumerator::Next() {

    FORMATETC inner{};
    HRESULT hresult = Ptr()->Next(1, &inner, nullptr);
    ZAF_THROW_IF_COM_ERROR(hresult);

    if (hresult == S_OK) {
        return FormatEtc{ inner };
    }
    return std::nullopt;
}


void FormatEtcEnumerator::Reset() {

    HRESULT hresult = Ptr()->Reset();
    ZAF_THROW_IF_COM_ERROR(hresult);
}

}
