#pragma once

/**
@file
    Defines the class zaf::clipboard::DataDescriptorEnumerator.
*/

#include <ObjIdl.h>
#include <optional>
#include <zaf/base/error/precondition_error.h>
#include <zaf/base/windows/com/com_ptr.h>
#include <zaf/clipboard/data_descriptor.h>

namespace zaf::clipboard {

class DataDescriptorEnumerator {
public:
    static DataDescriptorEnumerator FromPtr(COMPtr<IEnumFORMATETC> ptr) {
        ZAF_EXPECT(ptr);
        return DataDescriptorEnumerator{ std::move(ptr) };
    }

    const COMPtr<IEnumFORMATETC>& Ptr() const noexcept {
        return ptr_;
    }

    std::optional<DataDescriptor> Next();
    void Reset();

protected:
    explicit DataDescriptorEnumerator(COMPtr<IEnumFORMATETC> ptr) noexcept;

private:
    COMPtr<IEnumFORMATETC> ptr_;
};

}