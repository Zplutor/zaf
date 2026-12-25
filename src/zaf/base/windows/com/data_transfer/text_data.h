#pragma once

/**
@file
    Defines the `zaf::TextData` class.
*/

#include <string>
#include <zaf/base/windows/com/data_transfer/transferable_data.h>

namespace zaf {

/**
Represents a transferable data that contains text content.

@details
    Supported format types:
    - `zaf::ClipboardFormat::Text`

    Supported medium types:
    - `zaf::StorageMediumType::GlobalMem`
*/
class TextData : public TransferableData {
public:
    /**
    Constructs an empty instance.
    */
    TextData() noexcept = default;

    /**
    Constructs an instance with the specified text.

    @param text
        The text to be set in the instance.
    */
    explicit TextData(std::wstring text) noexcept;

    /**
    Gets the immutable reference of the text.

    @return
        The immutable reference of the text.
    */
    const std::wstring& Text() const noexcept;

    /**
    Gets the mutable reference of the text.

    @return
        The mutable reference of the text.
    */
    std::wstring& Text() noexcept;

    StorageMedium WriteToMedium(const FormatEtc& format_etc) const override;
    void ReadFromMedium(const StorageMedium& storage_medium, const FormatEtc& format_etc) override;

private:
    std::wstring text_;
};

}