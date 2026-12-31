#pragma once

/**
@file
    Defines the `zaf::DataObject` class.
*/

#include <ObjIdl.h>
#include <string>
#include <zaf/base/windows/com/com_ptr.h>
#include <zaf/base/windows/com/data_transfer/format_etc_enumerator.h>
#include <zaf/base/windows/com/data_transfer/transferable_data.h>

namespace zaf {

/**
Represents a data object that provides data in various formats for data transfer mechenisms, such
as clipboard and drag-and-drop.

@details
    This class is a wrapper for the `IDataObject` COM interface. Besides the methods that directly
    wrap the `IDataObject` methods, it also provides a high-level abstraction for transferring data
    through the `zaf::TransferableData` class, and some convenience methods that get or set 
    specific types of data in the data object.
*/
class DataObject {
public:
    /**
    Constructs an instance from the specified `IDataObject` COM pointer.

    @param ptr
        The `IDataObject` COM pointer. Its ownership will be transferred to the instance.

    @pre
        The `IDataObject` COM pointer is not null.

    @throw zaf::PreconditionError
    */
    explicit DataObject(COMPtr<IDataObject> ptr);

    DataObject(const DataObject&) noexcept = default;
    DataObject& operator=(const DataObject&) noexcept = default;

    DataObject(DataObject&&) noexcept = default;
    DataObject& operator=(DataObject&&) noexcept = default;

    /**
    Gets the underlying `IDataObject` COM pointer without transferring its ownership.

    @return
        The underlying `IDataObject` COM pointer.
    */
    const COMPtr<IDataObject>& Ptr() const noexcept;
    
    /**
    Enumerates supported formats for getting data in the data object.

    @return
        An enumerator that enumerates formats for getting data in the data object.

    @throw zaf::COMError
        Thrown if the operation fails.
    */
    FormatEtcEnumerator EnumerateFormatsForGetting() const;

    /**
    Enumerates supported formats for setting data in the data object.

    @return
        An enumerator that enumerates formats for setting data in the data object.

    @throw zaf::COMError
        Thrown if the operation fails.
    */
    FormatEtcEnumerator EnumerateFormatsForSetting() const;

    /**
    Retrieves the data in the specified format from the data object.

    @param format_etc
        The format specifying what data to retrieve.

    @return
        A storage medium containing the requested data.

    @throw zaf::COMError
        Thrown if the data cannot be retrieved in the specified format.
    */
    StorageMedium GetData(const FormatEtc& format_etc) const;

    /**
    Sets the data in the specified format to the data object.

    @param format_etc
        The format of the data to set.

    @param medium
        The storage medium containing the data to set. Its ownership will be transferred to the
        data object.

    @throw zaf::COMError
        Thrown if the data cannot be set.
    */
    void SetData(const FormatEtc& format_etc, StorageMedium storage_medium);

    /**
    Retrieves the data in the specified format from the data object and read its content into the
    specified `TransferableData` instance.

    @param format_etc
        The format specifying what data to retrieve.

    @param data
        The `TransferableData` instance to read the content into.

    @throw zaf::COMError
        Thrown if the data cannot be retrieved in the specified format.

    @throw zaf::InvalidDataError
        Thrown if the content of the data is invalid to be read into the `TransferableData` 
        instance.

    @throw ...
        Any exception may be thrown by the `TransferableData` implementation when reading the 
        content.

    @details
        This method is a convenience method that combines `DataObject::GetData()` and 
        `TransferableData::ReadFromMedium()`.
    */
    void GetData(const FormatEtc& format_etc, TransferableData& data) const;

    /**
    Sets the data provided by the specified `TransferableData` instance to the data object in the
    specified format.
    
    @param format_etc
        The format of the data to set.

    @param data
        The `TransferableData` instance that provides the data.

    @throw zaf::InvalidOperationError
        Thrown if the `TransferableData` instance cannot provide the data in the specified format.

    @throw zaf::InvalidDataError
        Thrown if the content in the `TransferableData` instance is invalid for the specified
        format.

    @throw zaf::COMError
        Thrown if the data cannot be set.

    @throw ...
        Any exception may be thrown by the `TransferableData` implementation when providing the 
        data.

    @details
        This method is a convenience method that combines `TransferableData::WriteToMedium()` and
        `DataObject::SetData()`.
    */
    void SetData(const FormatEtc& format_etc, const TransferableData& data);

    /**
    Retrieves text from the data object.

    @return
        Text in the data object.

    @throw std::bad_alloc

    @throw zaf::COMError
        Thrown if the text cannot be retrieved.

    @throw zaf::Win32Error
        Thrown if fails to read the text from the global memory.

    @throw zaf::InvalidDataError
        Thrown if the text data is invalid.

    @details
        This method is a convenience method that retrieves text from the data object in the 
        `zaf::ClipboardFormat::Text` format.
    */
    std::wstring GetText() const;

    /**
    Sets the specified text to the data object.

    @param text
        The text to set.

    @throw zaf::COMError
        Thrown if the text cannot be set.

    @throw zaf::Win32Error
        Thrown if fails to write the text to the global memory.

    @details
        This method is a convenience method that sets the specified text to the data object in the
        `zaf::ClipboardFormat::Text` format.
    */
    void SetText(std::wstring text);

private:
    COMPtr<IDataObject> ptr_;
};

}