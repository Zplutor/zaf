#pragma once

#include <vector>
#include <zaf/base/windows/com/data_transfer/format_etc.h>
#include <zaf/base/windows/com/data_transfer/storage_medium.h>

namespace zaf::internal {

class FormatItem {
public:
    FormatItem(const FormatEtc& format, StorageMedium medium) :
        format_(format),
        medium_(std::move(medium)) {

    }

    const FormatEtc& FormatEtc() const {
        return format_;
    }

    const StorageMedium& StorageMedium() const {
        return medium_;
    }

private:
    zaf::FormatEtc format_;
    zaf::StorageMedium medium_;
};

using FormatItemList = std::vector<FormatItem>;

}