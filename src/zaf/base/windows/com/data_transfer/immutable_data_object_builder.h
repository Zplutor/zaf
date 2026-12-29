#pragma once

/**
@file
    Defines the `zaf::ImmutableDataObjectBuilder` class.
*/

#include <zaf/base/non_copyable.h>
#include <zaf/base/windows/com/data_transfer/data_object.h>
#include <zaf/base/windows/com/data_transfer/internal/transferable_data_list.h>

namespace zaf {

/**
Represents a builder for creating an immutable data object.

@details
    An immutable data object contains a fixed list of data that cannot be changed by the 
    `SetData()` method. It is typically used to represent a data source that provides data in
    various formats for data transfer circumstances, such as setting data to the clipboard.

    Steps to use this class:
    - Create an instance of this class.
    - Call `AddData()` or other `Add*()` methods to add data in various formats to the instance.
    - Call `Build()` to create an immutable data object.
*/
class ImmutableDataObjectBuilder : NonCopyable {
public:
    ImmutableDataObjectBuilder() noexcept = default;

    ImmutableDataObjectBuilder(ImmutableDataObjectBuilder&&) noexcept = default;
    ImmutableDataObjectBuilder& operator=(ImmutableDataObjectBuilder&&) noexcept = default;

    /**
    Adds the specified transferable data in the specified format to the builder.

    @param format_etc
        The format of the transferable data, which will be used to match the data when it is
        retrieved from the built data object.

    @param data
        The transferable data to be added.

    @pre
        The transferable data is not null.

    @throw std::bad_alloc
    @throw zaf::PreconditionError
    */
    void AddData(const FormatEtc& format_etc, std::shared_ptr<TransferableData> data);

    /**
    Adds the specified text to the builder.

    @param text
        The text to be added.

    @throw std::bad_alloc

    @details
        This is a convenience method that adds the text in the `zaf::ClipboardFormat::Text` format
        and with the `zaf::StorageMediumType::GlobalMem` medium type.
    */
    void AddText(std::wstring text);

    /**
    Builds an immutable data object with the added data.

    @return
        An immutable data object contains all the added data.

    @throw std::bad_alloc

    @details
        After this method is called, all the added data are transferred to the built data object,
        and the builder is emptied. The builder can be reused to build another data object by
        adding new data.

        It is legally to call this method even if the builder is empty, in which case the built
        data object will not contain any data.
    */
    DataObject Build();

private:
    internal::TransferableDataList data_list_;
};

}