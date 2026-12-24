#include <gtest/gtest.h>
#include <zaf/base/error/invalid_data_error.h>
#include <zaf/base/error/invalid_operation_error.h>
#include <zaf/base/windows/com/data_transfer/drop_files_data.h>

using namespace zaf;
using namespace zaf::clipboard;

TEST(DropFilesDataTest, MediumTransfer) {

    auto test = [](const std::vector<std::filesystem::path>& paths) {
    
        DropFilesData source_data{ paths };
        auto medium = source_data.WriteToMedium(
            FormatEtc{ ClipboardFormat::DropFiles });

        DropFilesData destination_data;
        destination_data.ReadFromMedium(
            medium, 
            FormatEtc{ ClipboardFormat::DropFiles });

        return destination_data.GetFilePaths() == paths;
    };

    ASSERT_TRUE(test({ L"C:\\Windows\\Notepad.exe" }));
    ASSERT_TRUE(test({
        L"C:\\Windows\\Notepad.exe",
        L"C:\\Program Files\\RunAnywhere.exe"
    }));
}


TEST(DropFilesDataTest, SaveToMediumWithInvalidValue) {

    //Empty files.
    {
        DropFilesData data;
        ASSERT_THROW(
            data.WriteToMedium(FormatEtc{ ClipboardFormat::DropFiles }),
            InvalidDataError);
    }

    //Not rooted path.
    {
        DropFilesData data{ { L"Windows\\notepad.exe" }};
        ASSERT_THROW(data.WriteToMedium(
            FormatEtc{ ClipboardFormat::DropFiles }), 
            InvalidDataError);
    }
}


TEST(DropFilesDataTest, SaveToMediumWithUnsupportedArguments) {

    DropFilesData data{ { L"C:\\Windows\\Notepad.exe" } };

    ASSERT_THROW(data.WriteToMedium(
        FormatEtc{ ClipboardFormat::Text }),
        InvalidOperationError);

    ASSERT_THROW(
        data.WriteToMedium(FormatEtc{ ClipboardFormat::DropFiles, StorageMediumType::File }),
        InvalidOperationError);
}


TEST(DropFilesDataTest, LoadFromMediumWithUnsupportedArguments) {

    auto global_mem = GlobalMem::AllocMovable(10);
    auto medium = StorageMedium::FromGlobalMem(std::move(global_mem));

    DropFilesData data;
    ASSERT_THROW(
        data.ReadFromMedium(medium, FormatEtc{ ClipboardFormat::Text }),
        InvalidOperationError);

    ASSERT_THROW(
        data.ReadFromMedium({}, FormatEtc{ ClipboardFormat::DropFiles }),
        InvalidOperationError);
}