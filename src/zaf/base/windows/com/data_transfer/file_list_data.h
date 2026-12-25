#pragma once

/**
@file
    Defines the `zaf::FileListData` class.
*/

#include <filesystem>
#include <vector>
#include <zaf/base/windows/com/data_transfer/transferable_data.h>

namespace zaf {

/**
Represents a transferable data that contains file paths content.

@details
    Supported format types:
    - `zaf::ClipboardFormat::FileDrop`

    Supported medium types:
    - `zaf::StorageMediumType::GlobalMem`
*/
class FileListData : public TransferableData {
public:
    /**
    Constructs an empty instance.
    */
    FileListData() noexcept = default;

    /**
    Constructs an instance with the specified file paths.

    @param file_paths
        The file paths to be set in the instance.
    */
    explicit FileListData(std::vector<std::filesystem::path> file_paths) noexcept;

    /**
    Gets the immutable reference of file paths.

    @return
        The immutable reference of file paths.
    */
    const std::vector<std::filesystem::path>& FilePaths() const noexcept;

    /**
    Gets the mutable reference of file paths.

    @return
        The mutable reference of file paths.
    */
    std::vector<std::filesystem::path>& FilePaths() noexcept;

    StorageMedium WriteToMedium(const FormatEtc& format_etc) const override;
    void ReadFromMedium(const StorageMedium& storage_medium, const FormatEtc& format_etc) override;

private:
    std::vector<std::filesystem::path> paths_;
};

}