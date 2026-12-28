#include <zaf/base/windows/com/data_transfer/file_list_data.h>
#include <ShlObj.h>
#include <zaf/base/error/invalid_data_error.h>
#include <zaf/base/error/invalid_operation_error.h>

namespace zaf {

FileListData::FileListData(std::vector<std::filesystem::path> file_paths) noexcept : 
    paths_(std::move(file_paths)) {

}


const std::vector<std::filesystem::path>& FileListData::FilePaths() const noexcept {
    return paths_;
}


std::vector<std::filesystem::path>& FileListData::FilePaths() noexcept {
    return paths_;
}


StorageMedium FileListData::WriteToMedium(const FormatEtc& format_etc) const {

    if (format_etc.FormatType() != ClipboardFormat::FileDrop) {
        throw InvalidOperationError{ ZAF_SOURCE_LOCATION() };
    }

    if (format_etc.Aspect() != DataAspect::Content) {
        throw InvalidOperationError{ ZAF_SOURCE_LOCATION() };
    }

    if (!format_etc.MediumTypes().Contains(StorageMediumType::GlobalMem)) {
        throw InvalidOperationError{ ZAF_SOURCE_LOCATION() };
    }

    if (paths_.empty()) {
        throw InvalidDataError{ ZAF_SOURCE_LOCATION() };
    }

    std::wstring paths_buffer;
    for (const auto& each_path : paths_) {

        if (!each_path.is_absolute()) {
            throw InvalidDataError{ ZAF_SOURCE_LOCATION() };
        }

        paths_buffer += each_path;
        paths_buffer += L'\0';
    }
    paths_buffer += L'\0';

    auto total_buffer_size = sizeof(DROPFILES) + paths_buffer.size() * sizeof(wchar_t);
    auto global_mem = GlobalMem::AllocMovable(total_buffer_size);
    {
        auto lock = global_mem.Lock();

        auto drop_files_info = reinterpret_cast<DROPFILES*>(lock.Pointer());
        drop_files_info->pFiles = sizeof(DROPFILES);
        drop_files_info->pt = {};
        drop_files_info->fNC = FALSE;
        drop_files_info->fWide = TRUE;

        std::memcpy(drop_files_info + 1, paths_buffer.data(), total_buffer_size);
    }

    return StorageMedium::FromGlobalMem(std::move(global_mem));
}


void FileListData::ReadFromMedium(
    const StorageMedium& storage_medium, 
    const FormatEtc& format_etc) {

    if (format_etc.FormatType() != ClipboardFormat::FileDrop) {
        throw InvalidOperationError{ ZAF_SOURCE_LOCATION() };
    }

    if (format_etc.Aspect() != DataAspect::Content) {
        throw InvalidOperationError{ ZAF_SOURCE_LOCATION() };
    }

    if (storage_medium.Type() != StorageMediumType::GlobalMem) {
        throw InvalidOperationError{ ZAF_SOURCE_LOCATION() };
    }

    paths_.clear();

    auto global_mem = storage_medium.AsGlobalMem();
    auto lock = global_mem->Lock();
    auto drop_files_info = reinterpret_cast<HDROP>(const_cast<LPVOID>(lock.Pointer()));

    UINT file_count = DragQueryFile(drop_files_info, -1, nullptr, 0);
    for (UINT index = 0; index < file_count; ++index) {

        auto path_length = DragQueryFile(drop_files_info, index, nullptr, 0);
        //The returned value doesn't include the null terminator.
        auto buffer_length = path_length + 1;

        std::wstring path(buffer_length, '\0');
        path_length = DragQueryFile(drop_files_info, index, &path[0], buffer_length);
        path.resize(path_length);

        paths_.push_back(std::move(path));
    }
}

}