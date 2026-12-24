#include <zaf/control/internal/textual/text_box_clipboard_operation.h>
#include <zaf/base/as.h>
#include <zaf/base/error/invalid_operation_error.h>
#include <zaf/base/windows/clipboard/clipboard.h>
#include <zaf/base/windows/com/data_transfer/text_data.h>
#include <zaf/control/textual/styled_text_data.h>
#include <zaf/core/object/creation.h>

using namespace zaf::clipboard;
using namespace zaf::textual;

namespace zaf::internal {

void SaveStyledTextToClipboard(textual::StyledText styled_text) {

    StyledTextData clipboard_data{ std::move(styled_text) };

    auto data_object = DataObject::Create();

    //Unicode text format.
    data_object.SetData(FormatEtc{ ClipboardFormat::Text }, clipboard_data);

    //StyledText format.
    data_object.SetData(
        FormatEtc{ StyledTextData::FormatType() },
        clipboard_data);

    Clipboard::SetDataObject(data_object);
}


bool LoadStyledTextFromClipboard(
    const DataObject& data_object,
    textual::StyledText& styled_text, 
    bool& is_styled_text) {

    auto enumerator = data_object.EnumerateFormatEtcs();
    enumerator.Reset();

    do {

        auto format_etc = enumerator.Next();
        if (!format_etc) {
            break;
        }

        if (format_etc->Format() == StyledTextData::FormatType()) {
            try {
                StyledTextData styled_text_data;
                data_object.GetData(*format_etc, styled_text_data);
                styled_text = styled_text_data.Detach();
                is_styled_text = true;
                return true;
            }
            catch (...) {
                continue;
            }
        }
        else if (format_etc->Format() == ClipboardFormat::Text) {
            try {
                TextData text_data;
                data_object.GetData(*format_etc, text_data);
                styled_text.SetText(text_data.Detach());
                is_styled_text = false;
                return true;
            }
            catch (...) {
                continue;
            }
        }
    }
    while (true);

    return false;
}

}
