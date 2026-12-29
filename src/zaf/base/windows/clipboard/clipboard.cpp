#include <zaf/base/windows/clipboard/clipboard.h>
#include <strsafe.h>
#include <zaf/base/windows/com/com_error.h>
#include <zaf/base/windows/com/data_transfer/immutable_data_object_builder.h>
#include <zaf/base/windows/win32_error.h>
#include <zaf/base/windows/global_mem.h>
#include <zaf/base/non_copyable.h>

namespace zaf {
namespace {

class ClipboardGuard : NonCopyableNonMovable {
public:
    ClipboardGuard() {

        BOOL is_succeeded = OpenClipboard(nullptr);
        if (!is_succeeded) {
            ZAF_THROW_WIN32_ERROR(GetLastError());
        }
    }

    ~ClipboardGuard() {
        CloseClipboard();
    }
};

}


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