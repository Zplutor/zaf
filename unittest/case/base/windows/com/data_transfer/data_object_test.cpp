#include <gtest/gtest.h>
#include <zaf/base/as.h>
#include <zaf/base/windows/clipboard/clipboard.h>
#include <zaf/base/windows/com/data_transfer/data_object.h>
#include <zaf/base/windows/com/data_transfer/text_data.h>

using namespace zaf;
using namespace zaf::clipboard;

TEST(DataObjectTest, Create) {

    DataObject data_object = DataObject::Create();
    ASSERT_TRUE(data_object.Ptr());
}


TEST(DataObjectTest, SetAndGetText) {

    constexpr const wchar_t* TestText = L"DataObjectTestText";

    auto data_object = DataObject::Create();
    data_object.SetText(TestText);
    auto result = data_object.GetText();
    ASSERT_EQ(result, TestText);
}