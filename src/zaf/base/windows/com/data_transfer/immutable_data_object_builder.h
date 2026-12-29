#pragma once

#include <zaf/base/non_copyable.h>
#include <zaf/base/windows/com/data_transfer/data_object.h>
#include <zaf/base/windows/com/data_transfer/internal/transferable_data_list.h>

namespace zaf {

class ImmutableDataObjectBuilder : NonCopyable {
public:
    void AddData(const FormatEtc& format_etc, std::shared_ptr<TransferableData> data);
    void AddText(std::wstring text);

    DataObject Build();

private:
    internal::TransferableDataList data_list_;
};

}