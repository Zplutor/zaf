#pragma once

#include <string_view>
#include <zaf/base/windows/com/data_transfer/clipboard_data.h>

namespace zaf::clipboard {

class TextData : public ClipboardData {
public:
    TextData() = default;
    explicit TextData(std::wstring text);

    const std::wstring& Text() const {
        return text_;
    }

    [[nodiscard]]
    std::wstring Detach() {
        return std::move(text_);
    }

    StorageMedium WriteToMedium(const FormatEtc& format_etc) const override;
    void ReadFromMedium(const StorageMedium& medium, const FormatEtc& format_etc) override;

private:
    std::wstring text_;
};

}