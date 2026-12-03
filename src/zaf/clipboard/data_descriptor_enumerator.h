#pragma once

/**
@file
    Defines the class zaf::clipboard::DataDescriptorEnumerator.
*/

#include <ObjIdl.h>
#include <optional>
#include <zaf/base/windows/com_ptr.h>
#include <zaf/clipboard/data_descriptor.h>

namespace zaf::clipboard {

class DataDescriptorEnumerator {
public:
    explicit DataDescriptorEnumerator(COMPtr<IEnumFORMATETC> inner);

    const COMPtr<IEnumFORMATETC>& Ptr() const noexcept {
        return ptr_;
    }

    std::optional<DataDescriptor> Next();
    void Reset();

private:
    COMPtr<IEnumFORMATETC> ptr_;
};

}