#include <gtest/gtest.h>
#include <zaf/base/error/invalid_data_error.h>
#include <zaf/base/error/invalid_operation_error.h>
#include <zaf/base/windows/com/data_transfer/file_list_data.h>

using namespace zaf;

TEST(FileListDataTest, MediumTransfer) {

    auto test = [](const std::vector<std::filesystem::path>& paths) {
    
        FileListData source_data{ paths };
        auto medium = source_data.WriteToMedium(
            FormatEtc{ ClipboardFormat::FileDrop });

        FileListData destination_data;
        destination_data.ReadFromMedium(
            medium, 
            FormatEtc{ ClipboardFormat::FileDrop });

        return destination_data.FilePaths() == paths;
    };

    ASSERT_TRUE(test({ L"C:\\Windows\\Notepad.exe" }));
    ASSERT_TRUE(test({
        L"C:\\Windows\\Notepad.exe",
        L"C:\\Program Files\\RunAnywhere.exe"
    }));
}


TEST(FileListDataTest, SaveToMediumWithInvalidValue) {

    //Empty files.
    {
        FileListData data;
        ASSERT_THROW(
            data.WriteToMedium(FormatEtc{ ClipboardFormat::FileDrop }),
            InvalidDataError);
    }

    //Not rooted path.
    {
        FileListData data{ { L"Windows\\notepad.exe" }};
        ASSERT_THROW(data.WriteToMedium(
            FormatEtc{ ClipboardFormat::FileDrop }), 
            InvalidDataError);
    }
}


TEST(FileListDataTest, SaveToMediumWithUnsupportedArguments) {

    FileListData data{ { L"C:\\Windows\\Notepad.exe" } };

    ASSERT_THROW(data.WriteToMedium(
        FormatEtc{ ClipboardFormat::Text }),
        InvalidOperationError);

    ASSERT_THROW(
        data.WriteToMedium(FormatEtc{ ClipboardFormat::FileDrop, StorageMediumType::File }),
        InvalidOperationError);
}


TEST(FileListDataTest, LoadFromMediumWithUnsupportedArguments) {

    auto global_mem = GlobalMem::AllocMovable(10);
    auto medium = StorageMedium::FromGlobalMem(std::move(global_mem));

    FileListData data;
    ASSERT_THROW(
        data.ReadFromMedium(medium, FormatEtc{ ClipboardFormat::Text }),
        InvalidOperationError);

    ASSERT_THROW(
        data.ReadFromMedium({}, FormatEtc{ ClipboardFormat::FileDrop }),
        InvalidOperationError);
}