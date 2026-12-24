#pragma once

/**
@file
    Defines the class zaf::textual::StyledTextData;
*/

#include <zaf/base/windows/com/data_transfer/clipboard_data.h>
#include <zaf/control/textual/styled_text.h>

namespace zaf::textual {

/**
A class reads and writes StyledText data in the clipboard.
*/
class StyledTextData : public clipboard::ClipboardData {
public:
    static ClipboardFormat FormatType();

public:
    StyledTextData() = default;
    explicit StyledTextData(StyledText styled_text);

    StorageMedium WriteToMedium(const FormatEtc& format_etc) const override;

    void ReadFromMedium(
        const StorageMedium& medium,
        const FormatEtc& format_etc) override;

    [[nodiscard]]
    StyledText Detach() {
        return std::move(styled_text_);
    }

private:
    StorageMedium WriteToStyledTextFormat() const;

    static StyledText ReadStyledText(
        const StorageMedium& medium,
        const FormatEtc& format_etc);

    static StyledText ReadWithStyledTextFormat(const StorageMedium& medium);

private:
    StyledText styled_text_;
};

}