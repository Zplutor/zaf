#include <zaf/base/windows/com/data_transfer/data_object.h>
#include <zaf/base/error/precondition_error.h>
#include <zaf/base/windows/com/data_transfer/format_etc.h>
#include <zaf/base/windows/com/data_transfer/text_data.h>
#include <zaf/base/windows/com/com_error.h>

namespace zaf {

DataObject DataObject::FromPtr(COMPtr<IDataObject> ptr) {
    ZAF_EXPECT(ptr);
    return DataObject{ std::move(ptr) };
}


DataObject::DataObject(COMPtr<IDataObject> ptr) noexcept : ptr_(std::move(ptr)) {

}


const COMPtr<IDataObject>& DataObject::Ptr() const noexcept {
    return ptr_;
}


FormatEtcEnumerator DataObject::EnumerateFormatsForGetting() const {

    COMPtr<IEnumFORMATETC> ptr;
    HRESULT hresult = Ptr()->EnumFormatEtc(DATADIR_GET, ptr.Reset());
    ZAF_THROW_IF_COM_ERROR(hresult);

    return FormatEtcEnumerator::FromPtr(std::move(ptr));
}


FormatEtcEnumerator DataObject::EnumerateFormatsForSetting() const {

    COMPtr<IEnumFORMATETC> ptr;
    HRESULT hresult = Ptr()->EnumFormatEtc(DATADIR_SET, ptr.Reset());
    ZAF_THROW_IF_COM_ERROR(hresult);

    return FormatEtcEnumerator::FromPtr(std::move(ptr));
}


StorageMedium DataObject::GetData(const FormatEtc& format_etc) const {

    // GetData() requires a non-const FORMATETC, so we need to create a copy of the FORMATETC.
    auto format_etc_inner = format_etc.Inner();

    STGMEDIUM medium_inner{};
    HRESULT hresult = Ptr()->GetData(&format_etc_inner, &medium_inner);
    ZAF_THROW_IF_COM_ERROR(hresult);

    return StorageMedium{ medium_inner };
}


void DataObject::SetData(const FormatEtc& format_etc, StorageMedium storage_medium) {

    auto format_etc_inner = format_etc.Inner();
    auto medium_inner = storage_medium.Inner();

    //fRelease is set to TRUE to transfer the ownership of the medium to the data object.
    HRESULT hresult = Ptr()->SetData(&format_etc_inner, &medium_inner, TRUE);
    ZAF_THROW_IF_COM_ERROR(hresult);

    //Detach the medium as its ownership has been transfered.
    auto detached = storage_medium.Detach();
}


void DataObject::GetData(const FormatEtc& format_etc, TransferableData& data) const {
    auto medium = GetData(format_etc);
    data.ReadFromMedium(medium, format_etc);
}


void DataObject::SetData(const FormatEtc& format_etc, const TransferableData& data) {
    auto medium = data.WriteToMedium(format_etc);
    SetData(format_etc, std::move(medium));
}


std::wstring DataObject::GetText() const {

    FormatEtc format_etc{ ClipboardFormat::Text };
    TextData text_data;
    GetData(format_etc, text_data);
    return std::move(text_data.Text());
}


void DataObject::SetText(std::wstring text) {

    FormatEtc format_etc{ ClipboardFormat::Text };
    TextData text_data{ std::move(text) };
    SetData(format_etc, text_data);
}

}