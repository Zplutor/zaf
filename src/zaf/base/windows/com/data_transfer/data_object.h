#pragma once

/**
@file
    Defines the class zaf::DataObject.
*/

#include <ObjIdl.h>
#include <zaf/base/error/precondition_error.h>
#include <zaf/base/windows/com/com_ptr.h>
#include <zaf/clipboard/clipboard_data.h>
#include <zaf/base/windows/com/data_transfer/data_descriptor_enumerator.h>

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

    DataDescriptorEnumerator EnumerateDataDescriptors() const;

    void GetData(const DataDescriptor& data_descriptor, clipboard::ClipboardData& data) const;
    StorageMedium GetData(const DataDescriptor& data_descriptor) const;

    void SetData(const DataDescriptor& data_descriptor, const clipboard::ClipboardData& data);
    void SetData(const DataDescriptor& data_descriptor, StorageMedium medium);

    std::wstring GetText() const;
    void SetText(std::wstring text);

protected:
    explicit DataObject(COMPtr<IDataObject> ptr) noexcept : ptr_(std::move(ptr)) { }

private:
    COMPtr<IDataObject> ptr_;
};

}