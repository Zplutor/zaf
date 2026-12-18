#pragma once

#include <vector>
#include <zaf/base/windows/com/data_transfer/data_descriptor.h>
#include <zaf/base/windows/com/data_transfer/medium.h>

namespace zaf::clipboard::internal {

class FormatItem {
public:
    FormatItem(const DataDescriptor& format, Medium medium) :
        format_(format),
        medium_(std::move(medium)) {

    }

    const DataDescriptor& DataDescriptor() const {
        return format_;
    }

    const Medium& Medium() const {
        return medium_;
    }

private:
    zaf::DataDescriptor format_;
    zaf::Medium medium_;
};

using FormatItemList = std::vector<FormatItem>;

}