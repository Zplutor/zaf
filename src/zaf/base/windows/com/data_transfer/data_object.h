#pragma once

/**
@file
    Defines the `zaf::DataObject` class.
*/

#include <ObjIdl.h>
#include <zaf/base/windows/com/com_ptr.h>
#include <zaf/base/windows/com/data_transfer/format_etc_enumerator.h>
#include <zaf/base/windows/com/data_transfer/clipboard_data.h>

namespace zaf {

/**
An encapsulation class for the IDataObject interface.
*/
class DataObject {
public:
    /**
    Creates a DataObject.

    @return
        The new DataObject.
    */
    static DataObject Create();

    static DataObject FromPtr(COMPtr<IDataObject> ptr);

public:
    const COMPtr<IDataObject>& Ptr() const noexcept;
    
    /**
    Enumerates supported formats in the data object.

    @return
        An enumerator that enumerates supported formats in the data object.

    @throw zaf::COMError
        Thrown if the operation fails.
    */
    FormatEtcEnumerator EnumerateFormatEtcs() const;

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
    void SetData(const FormatEtc& format_etc, StorageMedium medium);

    void GetData(const FormatEtc& format_etc, clipboard::ClipboardData& data) const;

    void SetData(const FormatEtc& format_etc, const clipboard::ClipboardData& data);

    std::wstring GetText() const;
    void SetText(std::wstring text);

protected:
    explicit DataObject(COMPtr<IDataObject> ptr) noexcept;

private:
    COMPtr<IDataObject> ptr_;
};

}