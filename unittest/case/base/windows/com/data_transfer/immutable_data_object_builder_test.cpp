#include <memory>
#include <gtest/gtest.h>
#include <zaf/base/error/precondition_error.h>
#include <zaf/base/windows/com/com_error.h>
#include <zaf/base/windows/com/data_transfer/file_list_data.h>
#include <zaf/base/windows/com/data_transfer/immutable_data_object_builder.h>
#include <zaf/base/windows/com/data_transfer/text_data.h>

using namespace zaf;

static_assert(!std::is_copy_constructible_v<ImmutableDataObjectBuilder>);
static_assert(!std::is_copy_assignable_v<ImmutableDataObjectBuilder>);
static_assert(std::is_move_constructible_v<ImmutableDataObjectBuilder>);
static_assert(std::is_move_assignable_v<ImmutableDataObjectBuilder>);


TEST(ImmutableDataObjectBuilderTest, BuildEmpty) {

    ImmutableDataObjectBuilder builder;
    auto data_object = builder.Build();

    auto enumerator = data_object.EnumerateFormatsForGetting();
    ASSERT_FALSE(enumerator.Next().has_value());

    ASSERT_THROW(data_object.GetText(), COMError);
}


TEST(ImmutableDataObjectBuilderTest, AddText) {

    constexpr const wchar_t* TestText = L"ImmutableDataObjectBuilderTest";

    ImmutableDataObjectBuilder builder;
    builder.AddText(TestText);

    auto data_object = builder.Build();
    ASSERT_EQ(data_object.GetText(), TestText);
}


TEST(ImmutableDataObjectBuilderTest, AddData) {

    ImmutableDataObjectBuilder builder;
    builder.AddData(
        FormatEtc{ ClipboardFormat::Text },
        std::make_shared<TextData>(L"AddData"));

    auto data_object = builder.Build();

    TextData text_data;
    data_object.GetData(FormatEtc{ ClipboardFormat::Text }, text_data);
    ASSERT_EQ(text_data.Text(), L"AddData");
}


TEST(ImmutableDataObjectBuilderTest, AddDataNull) {

    ImmutableDataObjectBuilder builder;
    ASSERT_THROW(
        builder.AddData(FormatEtc{ ClipboardFormat::Text }, nullptr),
        PreconditionError);
}


TEST(ImmutableDataObjectBuilderTest, AddMultipleData) {

    const std::vector<std::filesystem::path> file_paths{
        L"C:\\Windows\\Notepad.exe",
        L"C:\\Program Files\\RunAnywhere.exe"
    };

    ImmutableDataObjectBuilder builder;
    builder.AddText(L"multiple");
    builder.AddData(
        FormatEtc{ ClipboardFormat::FileDrop },
        std::make_shared<FileListData>(file_paths));

    auto data_object = builder.Build();
    ASSERT_EQ(data_object.GetText(), L"multiple");

    FileListData file_list_data;
    data_object.GetData(FormatEtc{ ClipboardFormat::FileDrop }, file_list_data);
    ASSERT_EQ(file_list_data.FilePaths(), file_paths);
}


TEST(ImmutableDataObjectBuilderTest, BuildEmptiesBuilder) {

    ImmutableDataObjectBuilder builder;
    builder.AddText(L"first");

    auto first_data_object = builder.Build();
    ASSERT_EQ(first_data_object.GetText(), L"first");

    auto empty_data_object = builder.Build();
    ASSERT_THROW(empty_data_object.GetText(), COMError);

    builder.AddText(L"second");
    auto second_data_object = builder.Build();
    ASSERT_EQ(second_data_object.GetText(), L"second");
    ASSERT_EQ(first_data_object.GetText(), L"first");
}


TEST(ImmutableDataObjectBuilderTest, BuiltDataObjectIsImmutable) {

    ImmutableDataObjectBuilder builder;
    builder.AddText(L"immutable");
    auto data_object = builder.Build();

    ASSERT_THROW(data_object.SetText(L"changed"), COMError);
    ASSERT_EQ(data_object.GetText(), L"immutable");
}


TEST(ImmutableDataObjectBuilderTest, Move) {

    ImmutableDataObjectBuilder builder;
    builder.AddText(L"moved");

    ImmutableDataObjectBuilder moved_builder{ std::move(builder) };
    auto data_object = moved_builder.Build();
    ASSERT_EQ(data_object.GetText(), L"moved");

    auto empty_data_object = builder.Build();
    ASSERT_THROW(empty_data_object.GetText(), COMError);
}
