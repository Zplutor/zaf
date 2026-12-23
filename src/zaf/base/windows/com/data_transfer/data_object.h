#pragma once

/**
@file
    Defines the class zaf::DataObject.
*/

#include <ObjIdl.h>
#include <zaf/base/error/precondition_error.h>
#include <zaf/base/windows/com/com_ptr.h>
#include <zaf/clipboard/clipboard_data.h>
#include <zaf/base/windows/com/data_transfer/format_etc_enumerator.h>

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

    static DataObject FromPtr(COMPtr<IDataObject> ptr) {
        ZAF_EXPECT(ptr);
        return DataObject{ std::move(ptr) };
    }

    const COMPtr<IDataObject>& Ptr() const noexcept {
        return ptr_;
    }

    FormatEtcEnumerator EnumerateFormatEtcs() const;

    void GetData(const FormatEtc& format_etc, clipboard::ClipboardData& data) const;
    StorageMedium GetData(const FormatEtc& format_etc) const;

    void SetData(const FormatEtc& format_etc, const clipboard::ClipboardData& data);
    void SetData(const FormatEtc& format_etc, StorageMedium medium);

    std::wstring GetText() const;
    void SetText(std::wstring text);

protected:
    explicit DataObject(COMPtr<IDataObject> ptr) noexcept : ptr_(std::move(ptr)) { }

private:
    COMPtr<IDataObject> ptr_;
};

}