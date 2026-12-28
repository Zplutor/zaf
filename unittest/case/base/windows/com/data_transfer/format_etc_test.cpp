#include <gtest/gtest.h>
#include <zaf/base/windows/com/data_transfer/format_etc.h>

using namespace zaf;

TEST(FormatEtcTest, HasSameFormatAs) {

    FormatEtc format1{ ClipboardFormat::Text, StorageMediumType::GlobalMem };

    {
        FormatEtc format2 = format1;
        ASSERT_TRUE(format1.HasSameFormatAs(format2));
    }
    {
        FormatEtc format2 = format1;
        format2.SetMediumTypes({ StorageMediumType::File });
        ASSERT_TRUE(format1.HasSameFormatAs(format2));
    }
    {
        FORMATETC inner = format1.Inner();
        DVTARGETDEVICE device{};
        inner.ptd = &device;
        FormatEtc format2{ inner };
        ASSERT_TRUE(format1.HasSameFormatAs(format2));
    }
    {
        FormatEtc format2 = format1;
        format2.SetFormatType(ClipboardFormat{ CF_DIB });
        ASSERT_FALSE(format1.HasSameFormatAs(format2));
    }
    {
        FormatEtc format2 = format1;
        format2.SetAspect(DataAspect::Icon);
        ASSERT_FALSE(format1.HasSameFormatAs(format2));
    }
    {
        FormatEtc format2 = format1;
        format2.SetAspectIndex(0);
        ASSERT_FALSE(format1.HasSameFormatAs(format2));
    }
}


TEST(FormatEtcTest, IsCompatibleWith) {

    FormatEtc format1{ ClipboardFormat::Text, StorageMediumType::GlobalMem };

    {
        FormatEtc format2 = format1;
        ASSERT_TRUE(format1.IsCompatibleWith(format2));
    }
    {
        FormatEtc format2 = format1;
        format2.SetMediumTypes({ StorageMediumType::GlobalMem, StorageMediumType::File });
        ASSERT_TRUE(format1.IsCompatibleWith(format2));
    }
    {
        FormatEtc format2 = format1;
        format2.SetMediumTypes({ StorageMediumType::File });
        ASSERT_FALSE(format1.IsCompatibleWith(format2));
    }
    {
        FormatEtc format2 = format1;
        format2.SetFormatType(ClipboardFormat{ CF_DIB });
        ASSERT_FALSE(format1.IsCompatibleWith(format2));
    }
    {
        FormatEtc format2 = format1;
        format2.SetAspect(DataAspect::Icon);
        ASSERT_FALSE(format1.IsCompatibleWith(format2));
    }
    {
        FormatEtc format2 = format1;
        format2.SetAspectIndex(0);
        ASSERT_FALSE(format1.IsCompatibleWith(format2));
    }
    {
        FormatEtc format2 = format1;
        format2.SetMediumTypes({});
        ASSERT_FALSE(format1.IsCompatibleWith(format2));
    }
}
