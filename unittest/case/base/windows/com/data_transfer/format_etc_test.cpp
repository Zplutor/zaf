#include <gtest/gtest.h>
#include <zaf/base/windows/com/data_transfer/format_etc.h>

using namespace zaf;

TEST(FormatEtcTest, Equals_EqualFORMATETC) {

    FormatEtc format1{ ClipboardFormat::Text, StorageMediumType::GlobalMem };
    FORMATETC format2{};
    format2.cfFormat = CF_UNICODETEXT;
    format2.tymed = TYMED_HGLOBAL;
    format2.dwAspect = DVASPECT_CONTENT;
    format2.lindex = -1;
    format2.ptd = nullptr;
    ASSERT_TRUE(format1.Equals(format2));
}


TEST(FormatEtcTest, Equals_NotEqualFORMATETC) {

    FormatEtc format1{ ClipboardFormat::Text, StorageMediumType::GlobalMem };

    {
        FORMATETC format2 = format1.Inner();
        format2.cfFormat = CF_DIB;
        ASSERT_FALSE(format1.Equals(format2));
    }
    {
        FORMATETC format2 = format1.Inner();
        format2.dwAspect = DVASPECT_ICON;
        ASSERT_FALSE(format1.Equals(format2));
    }
    {
        FORMATETC format2 = format1.Inner();
        format2.lindex = 0;
        ASSERT_FALSE(format1.Equals(format2));
    }
    {
        FORMATETC format2 = format1.Inner();
        DVTARGETDEVICE device{};
        format2.ptd = &device;
        ASSERT_FALSE(format1.Equals(format2));
    }
    {
        FORMATETC format2 = format1.Inner();
        format2.tymed = TYMED_FILE;
        ASSERT_FALSE(format1.Equals(format2));
    }
}


TEST(FormatEtcTest, CompareEquality) {

    FormatEtc format1{ ClipboardFormat::Text, StorageMediumType::GlobalMem };

    {
        FormatEtc format2 = format1;
        ASSERT_TRUE(format1 == format2);
    }

    {
        FormatEtc format2 = format1;
        format2.SetFormat(ClipboardFormat{ CF_DIB });
        ASSERT_FALSE(format1 == format2);
    }
    {
        FormatEtc format2 = format1;
        format2.SetMediumTypes({ StorageMediumType::File });
        ASSERT_FALSE(format1 == format2);
    }
    {
        FormatEtc format2 = format1;
        format2.SetAspect(DataAspect::Icon);
        ASSERT_FALSE(format1 == format2);
    }
    {
        FormatEtc format2 = format1;
        format2.SetAspectIndex(0);
        ASSERT_FALSE(format1 == format2);
    }
}


TEST(FormatEtcTest, CompareLesser) {

    // Format is lesser, other fields are greater.
    {
        FormatEtc format1;
        format1.SetFormat(ClipboardFormat::MakePrivateFormat(1));
        format1.SetMediumTypes({ StorageMediumType::File });
        format1.SetAspect(DataAspect::Icon);
        format1.SetAspectIndex(1);

        FormatEtc format2;
        format2.SetFormat(ClipboardFormat::MakePrivateFormat(2));
        format2.SetMediumTypes({ StorageMediumType::GlobalMem });
        format2.SetAspect(DataAspect::Content);
        format2.SetAspectIndex(0);

        ASSERT_TRUE(format1 < format2);
    }

    // Format is equal, medium type is lesser, other fields are greater.
    {
        FormatEtc format1;
        format1.SetFormat(ClipboardFormat::Text);
        format1.SetMediumTypes({ StorageMediumType::GlobalMem });
        format1.SetAspect(DataAspect::Icon);
        format1.SetAspectIndex(1);

        FormatEtc format2;
        format2.SetFormat(ClipboardFormat::Text);
        format2.SetMediumTypes({ StorageMediumType::File });
        format2.SetAspect(DataAspect::Content);
        format2.SetAspectIndex(0);

        ASSERT_TRUE(format1 < format2);
    }

    // Format and medium type are equal, aspect is lesser, other fields are greater.
    {
        FormatEtc format1;
        format1.SetFormat(ClipboardFormat::Text);
        format1.SetMediumTypes({ StorageMediumType::GlobalMem });
        format1.SetAspect(DataAspect::Content);
        format1.SetAspectIndex(1);

        FormatEtc format2;
        format2.SetFormat(ClipboardFormat::Text);
        format2.SetMediumTypes({ StorageMediumType::GlobalMem });
        format2.SetAspect(DataAspect::Icon);
        format2.SetAspectIndex(0);

        ASSERT_TRUE(format1 < format2);
    }

    // Format, medium type and aspect are equal, aspect index is lesser.
    {
        FormatEtc format1;
        format1.SetFormat(ClipboardFormat::Text);
        format1.SetMediumTypes({ StorageMediumType::GlobalMem });
        format1.SetAspect(DataAspect::Content);
        format1.SetAspectIndex(1);

        FormatEtc format2;
        format2.SetFormat(ClipboardFormat::Text);
        format2.SetMediumTypes({ StorageMediumType::GlobalMem });
        format2.SetAspect(DataAspect::Content);
        format2.SetAspectIndex(2);

        ASSERT_TRUE(format1 < format2);
    }
}
