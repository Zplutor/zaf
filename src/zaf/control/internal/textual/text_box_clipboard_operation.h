#pragma once

#include <zaf/base/windows/com/data_transfer/data_object.h>
#include <zaf/control/textual/styled_text.h>

namespace zaf::internal {

void SaveStyledTextToClipboard(textual::StyledText styled_text);

bool LoadStyledTextFromClipboard(
    const DataObject& data_object,
    textual::StyledText& styled_text,
    bool& is_styled_text);

}
