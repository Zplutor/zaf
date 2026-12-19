#include <zaf/base/windows/com/data_transfer/data_object.h>
#include <zaf/base/as.h>
#include <zaf/clipboard/clipboard.h>
#include <zaf/base/windows/com/data_transfer/data_descriptor.h>
#include <zaf/base/windows/com/data_transfer/internal/data_object_impl.h>
#include <zaf/clipboard/drop_files_data.h>
#include <zaf/clipboard/text_data.h>
#include <zaf/base/windows/com/com_error.h>

namespace zaf {

DataObject DataObject::Create() {
    return DataObject::FromPtr(MakeCOMPtr<internal::DataObjectImpl>());
}


DataDescriptorEnumerator DataObject::EnumerateDataDescriptors() const {

    COMPtr<IEnumFORMATETC> enumerator_inner;
    HRESULT hresult = Ptr()->EnumFormatEtc(DATADIR_GET, enumerator_inner.Reset());
    ZAF_THROW_IF_COM_ERROR(hresult);

    return DataDescriptorEnumerator::FromPtr(std::move(enumerator_inner));
}


void DataObject::GetData(const DataDescriptor& data_descriptor, clipboard::ClipboardData& data) const {

    auto medium = GetData(data_descriptor);
    data.ReadFromMedium(medium, data_descriptor);
}


StorageMedium DataObject::GetData(const DataDescriptor& data_descriptor) const {

    auto descriptor_inner = data_descriptor.Inner();

    STGMEDIUM medium_inner{};
    HRESULT hresult = Ptr()->GetData(&descriptor_inner, &medium_inner);
    ZAF_THROW_IF_COM_ERROR(hresult);

    return StorageMedium{ medium_inner };
}


void DataObject::SetData(const DataDescriptor& data_descriptor, const clipboard::ClipboardData& data) {
    SetData(data_descriptor, data.WriteToMedium(data_descriptor));
}


void DataObject::SetData(const DataDescriptor& data_descriptor, StorageMedium medium) {

    auto descriptor_inner = data_descriptor.Inner();
    auto medium_inner = medium.Inner();

    //fRelease is set to TRUE to transfer the ownership of the medium to the data object.
    HRESULT hresult = Ptr()->SetData(&descriptor_inner, &medium_inner, TRUE);
    ZAF_THROW_IF_COM_ERROR(hresult);

    //Detach the medium as its ownership has been transfered.
    auto detached = medium.Detach();
}


std::wstring DataObject::GetText() const {

    clipboard::TextData text_data;
    GetData(DataDescriptor::FromFormatType(ClipboardFormat::Text), text_data);
    return text_data.Detach();
}


void DataObject::SetText(std::wstring text) {
    SetData(DataDescriptor::FromFormatType(ClipboardFormat::Text), clipboard::TextData{ std::move(text) });
}

}