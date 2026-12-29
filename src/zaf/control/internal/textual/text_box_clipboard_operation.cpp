#include <zaf/control/internal/textual/text_box_clipboard_operation.h>
#include <zaf/base/as.h>
#include <zaf/base/error/invalid_operation_error.h>
#include <zaf/base/windows/clipboard/clipboard.h>
#include <zaf/base/windows/com/data_transfer/immutable_data_object_builder.h>
#include <zaf/base/windows/com/data_transfer/text_data.h>
#include <zaf/control/textual/styled_text_data.h>
#include <zaf/core/object/creation.h>

using namespace zaf::textual;

namespace zaf::internal {

void SaveStyledTextToClipboard(textual::StyledText styled_text) {

    auto styled_text_data = std::make_shared<StyledTextData>(std::move(styled_text));

    ImmutableDataObjectBuilder builder;

    //Unicode text format.
    builder.AddData(FormatEtc{ ClipboardFormat::Text }, styled_text_data);

    //StyledText format.
    builder.AddData(FormatEtc{ StyledTextData::FormatType() }, styled_text_data);

    Clipboard::SetDataObject(builder.Build());
}


bool LoadStyledTextFromClipboard(
    const DataObject& data_object,
    textual::StyledText& styled_text, 
    bool& is_styled_text) {

    auto enumerator = data_object.EnumerateFormatsForGetting();
    enumerator.Reset();

    do {

        auto format_etc = enumerator.Next();
        if (!format_etc) {
            break;
        }

        if (format_etc->FormatType() == StyledTextData::FormatType()) {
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
        else if (format_etc->FormatType() == ClipboardFormat::Text) {
            try {
                TextData text_data;
                data_object.GetData(*format_etc, text_data);
                styled_text.SetText(std::move(text_data.Text()));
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
