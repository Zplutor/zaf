#pragma once

#include <memory>
#include <vector>
#include <zaf/base/windows/com/data_transfer/transferable_data.h>

namespace zaf::internal {

using TransferableDataList = std::vector<
    std::pair<FormatEtc, std::shared_ptr<const TransferableData>>
>;

}