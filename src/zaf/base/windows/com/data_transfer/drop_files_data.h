#pragma once

#include <filesystem>
#include <vector>
#include <zaf/base/windows/com/data_transfer/clipboard_data.h>

namespace zaf::clipboard {

class DropFilesData : public ClipboardData {
public:
    DropFilesData() = default;
    explicit DropFilesData(std::vector<std::filesystem::path> file_paths);

    const std::vector<std::filesystem::path>& GetFilePaths() const {
        return paths_;
    }

    StorageMedium WriteToMedium(const FormatEtc& format_etc) const override;
    void ReadFromMedium(const StorageMedium& medium, const FormatEtc& format_etc) override;

private:
    std::vector<std::filesystem::path> paths_;
};

}