#include <zaf/base/windows/clipboard/clipboard.h>
#include <zaf/base/windows/com/com_error.h>
#include <zaf/base/windows/com/data_transfer/immutable_data_object_builder.h>

namespace zaf {

DataObject Clipboard::GetDataObject() {

    COMPtr<IDataObject> ptr;
    HRESULT hresult = OleGetClipboard(ptr.Reset());
    ZAF_THROW_IF_COM_ERROR(hresult);

    return DataObject::FromPtr(std::move(ptr));
}


void Clipboard::SetDataObject(const std::optional<DataObject>& data_object) {

    HRESULT hresult = OleSetClipboard(data_object ? data_object->Ptr().Inner() : nullptr);
    ZAF_THROW_IF_COM_ERROR(hresult);
}


void Clipboard::Flush() {

    HRESULT hresult = OleFlushClipboard();
    ZAF_THROW_IF_COM_ERROR(hresult);
}


std::wstring Clipboard::GetText() {
    auto data_object = GetDataObject();
    return data_object.GetText();
}


void Clipboard::SetText(std::wstring text) {

    ImmutableDataObjectBuilder builder;
    builder.AddText(std::move(text));
    SetDataObject(builder.Build());
}

}