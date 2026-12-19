#pragma once

#include <vector>
#include <zaf/base/windows/com/data_transfer/data_descriptor.h>
#include <zaf/base/windows/com/data_transfer/storage_medium.h>

namespace zaf::internal {

class FormatItem {
public:
    FormatItem(const DataDescriptor& format, StorageMedium medium) :
        format_(format),
        medium_(std::move(medium)) {

    }

    const DataDescriptor& DataDescriptor() const {
        return format_;
    }

    const StorageMedium& StorageMedium() const {
        return medium_;
    }

private:
    zaf::DataDescriptor format_;
    zaf::StorageMedium medium_;
};

using FormatItemList = std::vector<FormatItem>;

}