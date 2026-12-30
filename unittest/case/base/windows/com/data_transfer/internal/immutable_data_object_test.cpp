#include <functional>
#include <memory>
#include <gtest/gtest.h>
#include <zaf/base/error/invalid_data_error.h>
#include <zaf/base/error/invalid_operation_error.h>
#include <zaf/base/windows/com/com_error.h>
#include <zaf/base/windows/com/com_ptr.h>
#include <zaf/base/windows/com/data_transfer/file_list_data.h>
#include <zaf/base/windows/com/data_transfer/internal/immutable_data_object.h>
#include <zaf/base/windows/com/data_transfer/storage_medium.h>
#include <zaf/base/windows/com/data_transfer/text_data.h>
#include <zaf/base/windows/win32_error.h>

using namespace zaf;
using namespace zaf::internal;

namespace {

class ThrowingData : public TransferableData {
public:
    explicit ThrowingData(std::function<void()> thrower) : thrower_(std::move(thrower)) {

    }

    StorageMedium WriteToMedium(const FormatEtc&) const override {
        thrower_();
        return {};
    }

    void ReadFromMedium(const StorageMedium&, const FormatEtc&) override {

    }

private:
    std::function<void()> thrower_;
};


COMPtr<ImmutableDataObject> MakeTextDataObject(std::wstring text) {

    TransferableDataList data_list;
    data_list.emplace_back(
        FormatEtc{ ClipboardFormat::Text },
        std::make_shared<TextData>(std::move(text)));
    return MakeCOMPtr<ImmutableDataObject>(std::move(data_list));
}


COMPtr<ImmutableDataObject> MakeThrowingDataObject(std::function<void()> thrower) {

    TransferableDataList data_list;
    data_list.emplace_back(
        FormatEtc{ ClipboardFormat::Text },
        std::make_shared<ThrowingData>(std::move(thrower)));
    return MakeCOMPtr<ImmutableDataObject>(std::move(data_list));
}


std::wstring ReadTextFromMedium(const STGMEDIUM& medium_inner) {

    StorageMedium medium{ medium_inner };
    TextData text_data;
    text_data.ReadFromMedium(medium, FormatEtc{ ClipboardFormat::Text });
    return std::move(text_data.Text());
}

}


TEST(ImmutableDataObjectTest, QueryInterface) {

    auto data_object = MakeCOMPtr<ImmutableDataObject>(TransferableDataList{});

    ASSERT_EQ(data_object->QueryInterface(IID_IUnknown, nullptr), E_INVALIDARG);

    COMPtr<IUnknown> unknown;
    ASSERT_EQ(data_object->QueryInterface(IID_IUnknown, unknown.ResetAsVoid()), S_OK);
    ASSERT_EQ(unknown.Inner(), static_cast<IUnknown*>(data_object.Inner()));

    COMPtr<IDataObject> other_data_object;
    ASSERT_EQ(data_object->QueryInterface(IID_IDataObject, other_data_object.ResetAsVoid()), S_OK);
    ASSERT_EQ(other_data_object.Inner(), static_cast<IDataObject*>(data_object.Inner()));

    COMPtr<IStream> unsupported;
    ASSERT_EQ(data_object->QueryInterface(IID_IStream, unsupported.ResetAsVoid()), E_NOINTERFACE);
    ASSERT_EQ(unsupported.Inner(), nullptr);
}


TEST(ImmutableDataObjectTest, AddRefAndRelease) {

    auto data_object = MakeCOMPtr<ImmutableDataObject>(TransferableDataList{});
    ASSERT_EQ(data_object->AddRef(), 2);
    ASSERT_EQ(data_object->Release(), 1);
}


TEST(ImmutableDataObjectTest, DataList) {

    TransferableDataList data_list;
    data_list.emplace_back(
        FormatEtc{ ClipboardFormat::Text },
        std::make_shared<TextData>(L"DataList"));

    auto data_object = MakeCOMPtr<ImmutableDataObject>(data_list);
    ASSERT_EQ(data_object->DataList().size(), 1);
    ASSERT_TRUE(data_object->DataList()[0].first.HasSameFormatAs(data_list[0].first));
    ASSERT_EQ(data_object->DataList()[0].second, data_list[0].second);
}


TEST(ImmutableDataObjectTest, GetData) {

    constexpr const wchar_t* TestText = L"ImmutableDataObjectTest";
    auto data_object = MakeTextDataObject(TestText);

    FORMATETC format = FormatEtc{ ClipboardFormat::Text }.Inner();
    STGMEDIUM medium_inner{};
    ASSERT_EQ(data_object->GetData(&format, &medium_inner), S_OK);
    ASSERT_EQ(ReadTextFromMedium(medium_inner), TestText);
}


TEST(ImmutableDataObjectTest, GetDataInvalidArguments) {

    auto data_object = MakeTextDataObject(L"GetDataInvalidArguments");

    FORMATETC format = FormatEtc{ ClipboardFormat::Text }.Inner();
    STGMEDIUM medium_inner{};

    ASSERT_EQ(data_object->GetData(nullptr, &medium_inner), E_INVALIDARG);
    ASSERT_EQ(data_object->GetData(&format, nullptr), E_INVALIDARG);
}


TEST(ImmutableDataObjectTest, GetDataUnsupportedFormat) {

    auto data_object = MakeTextDataObject(L"GetDataUnsupportedFormat");

    FORMATETC format = FormatEtc{ ClipboardFormat::FileDrop }.Inner();
    STGMEDIUM medium_inner{};
    ASSERT_EQ(data_object->GetData(&format, &medium_inner), DV_E_FORMATETC);

    format = FormatEtc{ ClipboardFormat::Text, StorageMediumType::File }.Inner();
    ASSERT_EQ(data_object->GetData(&format, &medium_inner), DV_E_FORMATETC);

    FormatEtc icon_format{ ClipboardFormat::Text };
    icon_format.SetAspect(DataAspect::Icon);
    format = icon_format.Inner();
    ASSERT_EQ(data_object->GetData(&format, &medium_inner), DV_E_FORMATETC);
}


TEST(ImmutableDataObjectTest, GetDataEmpty) {

    auto data_object = MakeCOMPtr<ImmutableDataObject>(TransferableDataList{});

    FORMATETC format = FormatEtc{ ClipboardFormat::Text }.Inner();
    STGMEDIUM medium_inner{};
    ASSERT_EQ(data_object->GetData(&format, &medium_inner), DV_E_FORMATETC);
}


TEST(ImmutableDataObjectTest, GetDataWriteFailure) {

    FORMATETC format = FormatEtc{ ClipboardFormat::Text }.Inner();
    STGMEDIUM medium_inner{};

    {
        auto data_object = MakeThrowingDataObject([]() {
            throw std::bad_alloc{};
        });
        ASSERT_EQ(data_object->GetData(&format, &medium_inner), E_OUTOFMEMORY);
    }
    {
        auto data_object = MakeThrowingDataObject([]() {
            throw Win32Error{ ERROR_ACCESS_DENIED };
        });
        ASSERT_EQ(
            data_object->GetData(&format, &medium_inner),
            HRESULT_FROM_WIN32(ERROR_ACCESS_DENIED));
    }
    {
        auto data_object = MakeThrowingDataObject([]() {
            throw COMError{ E_ACCESSDENIED };
        });
        ASSERT_EQ(data_object->GetData(&format, &medium_inner), E_ACCESSDENIED);
    }
    {
        auto data_object = MakeThrowingDataObject([]() {
            throw InvalidOperationError{ ZAF_SOURCE_LOCATION() };
        });
        ASSERT_EQ(data_object->GetData(&format, &medium_inner), E_UNEXPECTED);
    }

    // The content in the transferable data is invalid for the specified format.
    {
        TransferableDataList data_list;
        data_list.emplace_back(
            FormatEtc{ ClipboardFormat::FileDrop },
            std::make_shared<FileListData>());

        auto data_object = MakeCOMPtr<ImmutableDataObject>(std::move(data_list));
        FORMATETC file_format = FormatEtc{ ClipboardFormat::FileDrop }.Inner();
        ASSERT_EQ(data_object->GetData(&file_format, &medium_inner), E_UNEXPECTED);
    }
}


TEST(ImmutableDataObjectTest, QueryGetData) {

    auto data_object = MakeTextDataObject(L"QueryGetData");

    ASSERT_EQ(data_object->QueryGetData(nullptr), E_INVALIDARG);

    FORMATETC format = FormatEtc{ ClipboardFormat::Text }.Inner();
    ASSERT_EQ(data_object->QueryGetData(&format), S_OK);

    format = FormatEtc{ ClipboardFormat::FileDrop }.Inner();
    ASSERT_EQ(data_object->QueryGetData(&format), DV_E_FORMATETC);
}


TEST(ImmutableDataObjectTest, EnumFormatEtc) {

    TransferableDataList data_list;
    data_list.emplace_back(
        FormatEtc{ ClipboardFormat::Text },
        std::make_shared<TextData>(L"EnumFormatEtc"));
    data_list.emplace_back(
        FormatEtc{ ClipboardFormat::FileDrop },
        std::make_shared<FileListData>(
            std::vector<std::filesystem::path>{ L"C:\\Windows\\Notepad.exe" }));

    auto data_object = MakeCOMPtr<ImmutableDataObject>(std::move(data_list));

    ASSERT_EQ(data_object->EnumFormatEtc(DATADIR_GET, nullptr), E_INVALIDARG);
    ASSERT_EQ(data_object->EnumFormatEtc(DATADIR_SET, nullptr), E_INVALIDARG);

    COMPtr<IEnumFORMATETC> unused_enumerator;
    ASSERT_EQ(data_object->EnumFormatEtc(DATADIR_SET, unused_enumerator.Reset()), E_NOTIMPL);
    ASSERT_EQ(unused_enumerator.Inner(), nullptr);
    ASSERT_EQ(data_object->EnumFormatEtc(0, unused_enumerator.Reset()), E_INVALIDARG);
    ASSERT_EQ(unused_enumerator.Inner(), nullptr);

    COMPtr<IEnumFORMATETC> enumerator;
    ASSERT_EQ(data_object->EnumFormatEtc(DATADIR_GET, enumerator.Reset()), S_OK);
    ASSERT_NE(enumerator.Inner(), nullptr);

    FORMATETC formats[2]{};
    ULONG fetched{};
    ASSERT_EQ(enumerator->Next(2, formats, &fetched), S_OK);
    ASSERT_EQ(fetched, 2);
    ASSERT_EQ(formats[0].cfFormat, CF_UNICODETEXT);
    ASSERT_EQ(formats[1].cfFormat, CF_HDROP);

    ASSERT_EQ(enumerator->Next(1, formats, &fetched), S_FALSE);
}


TEST(ImmutableDataObjectTest, UnimplementedMethods) {

    auto data_object = MakeTextDataObject(L"UnimplementedMethods");

    ASSERT_EQ(data_object->GetDataHere(nullptr, nullptr), E_NOTIMPL);
    ASSERT_EQ(data_object->GetCanonicalFormatEtc(nullptr, nullptr), E_NOTIMPL);
    ASSERT_EQ(data_object->SetData(nullptr, nullptr, TRUE), E_NOTIMPL);
    ASSERT_EQ(data_object->DAdvise(nullptr, 0, nullptr, nullptr), E_NOTIMPL);
    ASSERT_EQ(data_object->DUnadvise(0), E_NOTIMPL);
    ASSERT_EQ(data_object->EnumDAdvise(nullptr), E_NOTIMPL);
}
