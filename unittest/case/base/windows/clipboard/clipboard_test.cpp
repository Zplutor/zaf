#include <Windows.h>
#include <gtest/gtest.h>
#include <zaf/base/error/invalid_type_error.h>
#include <zaf/base/windows/win32_error.h>
#include <zaf/base/windows/global_mem.h>
#include <zaf/base/windows/clipboard/clipboard.h>
#include <zaf/base/windows/com/data_transfer/file_list_data.h>
#include <zaf/base/windows/com/data_transfer/immutable_data_object_builder.h>
#include <zaf/base/windows/com/data_transfer/text_data.h>
#include <zaf/core/object/creation.h>
#include <zaf/core/object/boxing/string.h>
#include <zaf/window/window.h>

using namespace zaf;

static_assert(!std::is_default_constructible_v<Clipboard>);

TEST(ClipboardTest, GetAndSetText) {

    constexpr const wchar_t* TestText = L"Zaf clipboard unit test";

    Clipboard::SetText(TestText);
    auto text = Clipboard::GetText();
    ASSERT_EQ(text, TestText);
}


TEST(ClipboardTest, GetTextFail) {

    //Fails to open clipboard.
    {
        auto clipboard_window = zaf::Create<zaf::Window>();
        auto window_holder = clipboard_window->CreateHandle();

        OpenClipboard(clipboard_window->Handle());
        ASSERT_THROW(Clipboard::GetText(), zaf::COMError);
        CloseClipboard();
    }

    //Not unicode text format.
    {
        OpenClipboard(nullptr);
        EmptyClipboard();

        auto memory = zaf::GlobalMem::AllocMovableFromString(L"test");
        HANDLE data = SetClipboardData(CF_PRIVATEFIRST + 1, memory.Detach());
        ASSERT_NE(data, nullptr);

        ASSERT_THROW(Clipboard::GetText(), zaf::COMError);
        CloseClipboard();
    }
}


TEST(ClipboardTest, SetTextFail) {

    //Fails to open clipboard.
    auto clipboard_window = zaf::Create<zaf::Window>();
    auto window_holder = clipboard_window->CreateHandle();

    OpenClipboard(clipboard_window->Handle());
    ASSERT_THROW(Clipboard::SetText(L"asdfaa"), zaf::COMError);
    CloseClipboard();
}


TEST(ClipboardTest, SetDataObject) {

    auto text = L"SetDataObject" + std::to_wstring(std::time(nullptr));

    ImmutableDataObjectBuilder builder;
    builder.AddText(text);

    Clipboard::SetDataObject(builder.Build());

    auto text_in_clipboard = Clipboard::GetText();
    ASSERT_EQ(text_in_clipboard, text);
}


TEST(ClipboardTest, Clear) {

    Clipboard::SetText(L"Clear");
    ASSERT_EQ(Clipboard::GetText(), L"Clear");

    Clipboard::Clear();
    ASSERT_THROW(Clipboard::GetText(), zaf::COMError);
}