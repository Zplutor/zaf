#pragma once

/**
@file
    Defines the class zaf::clipboard::DataObject.
*/

#include <ObjIdl.h>
#include <zaf/base/error/precondition_error.h>
#include <zaf/base/windows/com_ptr.h>
#include <zaf/clipboard/clipboard_data.h>
#include <zaf/clipboard/data_descriptor_enumerator.h>
#include <zaf/clipboard/format_type.h>

namespace zaf::clipboard {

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

    explicit DataObject(COMPtr<IDataObject> ptr) : ptr_(std::move(ptr)) {
        ZAF_EXPECT(ptr_);
    }

    const COMPtr<IDataObject>& Ptr() const noexcept {
        return ptr_;
    }

    DataDescriptorEnumerator EnumerateDataDescriptors() const;

    void GetData(const DataDescriptor& data_descriptor, ClipboardData& data) const;
    Medium GetData(const DataDescriptor& data_descriptor) const;

    void SetData(const DataDescriptor& data_descriptor, const ClipboardData& data);
    void SetData(const DataDescriptor& data_descriptor, Medium medium);

    std::wstring GetText() const;
    void SetText(std::wstring text);

private:
    COMPtr<IDataObject> ptr_;
};

}