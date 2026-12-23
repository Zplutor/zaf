#include <zaf/base/windows/com/data_transfer/data_object.h>
#include <zaf/base/as.h>
#include <zaf/clipboard/clipboard.h>
#include <zaf/base/windows/com/data_transfer/format_etc.h>
#include <zaf/base/windows/com/data_transfer/internal/data_object_impl.h>
#include <zaf/clipboard/drop_files_data.h>
#include <zaf/clipboard/text_data.h>
#include <zaf/base/windows/com/com_error.h>

namespace zaf {

DataObject DataObject::Create() {
    return DataObject::FromPtr(MakeCOMPtr<internal::DataObjectImpl>());
}


FormatEtcEnumerator DataObject::EnumerateFormatEtcs() const {

    COMPtr<IEnumFORMATETC> enumerator_inner;
    HRESULT hresult = Ptr()->EnumFormatEtc(DATADIR_GET, enumerator_inner.Reset());
    ZAF_THROW_IF_COM_ERROR(hresult);

    return FormatEtcEnumerator::FromPtr(std::move(enumerator_inner));
}


void DataObject::GetData(const FormatEtc& format_etc, clipboard::ClipboardData& data) const {

    auto medium = GetData(format_etc);
    data.ReadFromMedium(medium, format_etc);
}


StorageMedium DataObject::GetData(const FormatEtc& format_etc) const {

    auto format_etc_inner = format_etc.Inner();

    STGMEDIUM medium_inner{};
    HRESULT hresult = Ptr()->GetData(&format_etc_inner, &medium_inner);
    ZAF_THROW_IF_COM_ERROR(hresult);

    return StorageMedium{ medium_inner };
}


void DataObject::SetData(const FormatEtc& format_etc, const clipboard::ClipboardData& data) {
    SetData(format_etc, data.WriteToMedium(format_etc));
}


void DataObject::SetData(const FormatEtc& format_etc, StorageMedium medium) {

    auto format_etc_inner = format_etc.Inner();
    auto medium_inner = medium.Inner();

    //fRelease is set to TRUE to transfer the ownership of the medium to the data object.
    HRESULT hresult = Ptr()->SetData(&format_etc_inner, &medium_inner, TRUE);
    ZAF_THROW_IF_COM_ERROR(hresult);

    //Detach the medium as its ownership has been transfered.
    auto detached = medium.Detach();
}


std::wstring DataObject::GetText() const {

    clipboard::TextData text_data;
    GetData(FormatEtc{ ClipboardFormat::Text }, text_data);
    return text_data.Detach();
}


void DataObject::SetText(std::wstring text) {
    SetData(FormatEtc{ ClipboardFormat::Text }, clipboard::TextData{ std::move(text) });
}

}