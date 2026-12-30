#include <memory>
#include <gtest/gtest.h>
#include <zaf/base/windows/com/com_ptr.h>
#include <zaf/base/windows/com/data_transfer/file_list_data.h>
#include <zaf/base/windows/com/data_transfer/internal/immutable_data_format_enumerator.h>
#include <zaf/base/windows/com/data_transfer/text_data.h>

using namespace zaf;
using namespace zaf::internal;

namespace {

COMPtr<ImmutableDataObject> MakeDataObjectWithTwoFormats() {

    TransferableDataList data_list;
    data_list.emplace_back(
        FormatEtc{ ClipboardFormat::Text },
        std::make_shared<TextData>(L"ImmutableDataFormatEnumeratorTest"));
    data_list.emplace_back(
        FormatEtc{ ClipboardFormat::FileDrop },
        std::make_shared<FileListData>(
            std::vector<std::filesystem::path>{ L"C:\\Windows\\Notepad.exe" }));
    return MakeCOMPtr<ImmutableDataObject>(std::move(data_list));
}


COMPtr<ImmutableDataFormatEnumerator> MakeEnumerator(
    COMPtr<ImmutableDataObject> data_object) {

    return MakeCOMPtr<ImmutableDataFormatEnumerator>(std::move(data_object));
}

}


TEST(ImmutableDataFormatEnumeratorTest, QueryInterface) {

    auto enumerator = MakeEnumerator(MakeDataObjectWithTwoFormats());

    ASSERT_EQ(enumerator->QueryInterface(IID_IUnknown, nullptr), E_INVALIDARG);

    COMPtr<IUnknown> unknown;
    ASSERT_EQ(enumerator->QueryInterface(IID_IUnknown, unknown.ResetAsVoid()), S_OK);
    ASSERT_EQ(unknown.Inner(), static_cast<IUnknown*>(enumerator.Inner()));

    COMPtr<IEnumFORMATETC> enum_format_etc;
    ASSERT_EQ(
        enumerator->QueryInterface(IID_IEnumFORMATETC, enum_format_etc.ResetAsVoid()),
        S_OK);
    ASSERT_EQ(enum_format_etc.Inner(), static_cast<IEnumFORMATETC*>(enumerator.Inner()));

    COMPtr<IStream> unsupported;
    ASSERT_EQ(enumerator->QueryInterface(IID_IStream, unsupported.ResetAsVoid()), E_NOINTERFACE);
    ASSERT_EQ(unsupported.Inner(), nullptr);
}


TEST(ImmutableDataFormatEnumeratorTest, AddRefAndRelease) {

    auto enumerator = MakeEnumerator(MakeDataObjectWithTwoFormats());
    ASSERT_EQ(enumerator->AddRef(), 2);
    ASSERT_EQ(enumerator->Release(), 1);
}


TEST(ImmutableDataFormatEnumeratorTest, Next) {

    auto enumerator = MakeEnumerator(MakeDataObjectWithTwoFormats());

    FORMATETC format{};
    ASSERT_EQ(enumerator->Next(1, &format, nullptr), S_OK);
    ASSERT_EQ(format.cfFormat, CF_UNICODETEXT);

    ULONG fetched{};
    ASSERT_EQ(enumerator->Next(1, &format, &fetched), S_OK);
    ASSERT_EQ(fetched, 1);
    ASSERT_EQ(format.cfFormat, CF_HDROP);

    ASSERT_EQ(enumerator->Next(1, &format, &fetched), S_FALSE);
}


TEST(ImmutableDataFormatEnumeratorTest, NextMultiple) {

    auto enumerator = MakeEnumerator(MakeDataObjectWithTwoFormats());

    FORMATETC formats[2]{};
    ULONG fetched{};
    ASSERT_EQ(enumerator->Next(2, formats, &fetched), S_OK);
    ASSERT_EQ(fetched, 2);
    ASSERT_EQ(formats[0].cfFormat, CF_UNICODETEXT);
    ASSERT_EQ(formats[1].cfFormat, CF_HDROP);
}


TEST(ImmutableDataFormatEnumeratorTest, NextPartial) {

    auto enumerator = MakeEnumerator(MakeDataObjectWithTwoFormats());

    FORMATETC formats[3]{};
    ULONG fetched{};
    ASSERT_EQ(enumerator->Next(3, formats, &fetched), S_OK);
    ASSERT_EQ(fetched, 2);
    ASSERT_EQ(formats[0].cfFormat, CF_UNICODETEXT);
    ASSERT_EQ(formats[1].cfFormat, CF_HDROP);

    ASSERT_EQ(enumerator->Next(1, formats, &fetched), S_FALSE);
}


TEST(ImmutableDataFormatEnumeratorTest, NextInvalidArguments) {

    auto enumerator = MakeEnumerator(MakeDataObjectWithTwoFormats());

    FORMATETC formats[2]{};
    ULONG fetched{};

    ASSERT_EQ(enumerator->Next(1, nullptr, &fetched), E_INVALIDARG);
    ASSERT_EQ(enumerator->Next(2, formats, nullptr), E_INVALIDARG);

    // Invalid arguments should not move the enumeration cursor.
    ASSERT_EQ(enumerator->Next(1, formats, &fetched), S_OK);
    ASSERT_EQ(formats[0].cfFormat, CF_UNICODETEXT);
}


TEST(ImmutableDataFormatEnumeratorTest, NextEmpty) {

    auto data_object = MakeCOMPtr<ImmutableDataObject>(TransferableDataList{});
    auto enumerator = MakeEnumerator(std::move(data_object));

    FORMATETC format{};
    ULONG fetched{};
    ASSERT_EQ(enumerator->Next(1, &format, &fetched), S_FALSE);
}


TEST(ImmutableDataFormatEnumeratorTest, NextZero) {

    auto enumerator = MakeEnumerator(MakeDataObjectWithTwoFormats());

    FORMATETC format{};
    ULONG fetched{ 1 };
    ASSERT_EQ(enumerator->Next(0, &format, &fetched), S_OK);
    ASSERT_EQ(fetched, 0);

    // Passing 0 should not move the enumeration cursor.
    ASSERT_EQ(enumerator->Next(1, &format, nullptr), S_OK);
    ASSERT_EQ(format.cfFormat, CF_UNICODETEXT);

    fetched = 1;
    ASSERT_EQ(enumerator->Next(0, &format, &fetched), S_OK);
    ASSERT_EQ(fetched, 0);

    ASSERT_EQ(enumerator->Next(1, &format, nullptr), S_OK);
    ASSERT_EQ(format.cfFormat, CF_HDROP);

    ASSERT_EQ(enumerator->Next(0, &format, &fetched), S_FALSE);
}


TEST(ImmutableDataFormatEnumeratorTest, Skip) {

    auto enumerator = MakeEnumerator(MakeDataObjectWithTwoFormats());

    ASSERT_EQ(enumerator->Skip(1), S_OK);

    FORMATETC format{};
    ULONG fetched{};
    ASSERT_EQ(enumerator->Next(1, &format, &fetched), S_OK);
    ASSERT_EQ(format.cfFormat, CF_HDROP);

    ASSERT_EQ(enumerator->Skip(1), S_FALSE);

    ASSERT_EQ(enumerator->Reset(), S_OK);
    ASSERT_EQ(enumerator->Skip(2), S_OK);
    ASSERT_EQ(enumerator->Next(1, &format, &fetched), S_FALSE);

    ASSERT_EQ(enumerator->Reset(), S_OK);
    ASSERT_EQ(enumerator->Skip(3), S_FALSE);
    ASSERT_EQ(enumerator->Next(1, &format, &fetched), S_OK);
    ASSERT_EQ(format.cfFormat, CF_UNICODETEXT);
}


TEST(ImmutableDataFormatEnumeratorTest, Reset) {

    auto enumerator = MakeEnumerator(MakeDataObjectWithTwoFormats());

    FORMATETC format{};
    ULONG fetched{};
    ASSERT_EQ(enumerator->Next(1, &format, &fetched), S_OK);
    ASSERT_EQ(format.cfFormat, CF_UNICODETEXT);

    ASSERT_EQ(enumerator->Reset(), S_OK);
    ASSERT_EQ(enumerator->Next(1, &format, &fetched), S_OK);
    ASSERT_EQ(format.cfFormat, CF_UNICODETEXT);
}


TEST(ImmutableDataFormatEnumeratorTest, Clone) {

    auto enumerator = MakeEnumerator(MakeDataObjectWithTwoFormats());

    ASSERT_EQ(enumerator->Clone(nullptr), E_INVALIDARG);

    FORMATETC format{};
    ULONG fetched{};
    ASSERT_EQ(enumerator->Next(1, &format, &fetched), S_OK);
    ASSERT_EQ(format.cfFormat, CF_UNICODETEXT);

    COMPtr<IEnumFORMATETC> cloned;
    ASSERT_EQ(enumerator->Clone(cloned.Reset()), S_OK);
    ASSERT_NE(cloned.Inner(), nullptr);

    ASSERT_EQ(cloned->Next(1, &format, &fetched), S_OK);
    ASSERT_EQ(format.cfFormat, CF_HDROP);

    ASSERT_EQ(enumerator->Next(1, &format, &fetched), S_OK);
    ASSERT_EQ(format.cfFormat, CF_HDROP);
}


TEST(ImmutableDataFormatEnumeratorTest, HoldsDataObject) {

    COMPtr<ImmutableDataFormatEnumerator> enumerator;
    {
        auto data_object = MakeDataObjectWithTwoFormats();
        enumerator = MakeEnumerator(data_object);
    }

    FORMATETC format{};
    ASSERT_EQ(enumerator->Next(1, &format, nullptr), S_OK);
    ASSERT_EQ(format.cfFormat, CF_UNICODETEXT);
}
