#include <gtest/gtest.h>
#include <zaf/io/stream/memory_stream.h>
#include <zaf/control/textual/styled_text.h>
#include <zaf/core/object/creation.h>
#include <zaf/xml/xml_error.h>
#include <zaf/xml/xml_reader.h>
#include <zaf/xml/xml_writer.h>

using namespace zaf;
using namespace zaf::textual;

static_assert(!std::is_copy_constructible_v<StyledText>);
static_assert(!std::is_copy_assignable_v<StyledText>);
static_assert(std::is_move_constructible_v<StyledText>);
static_assert(std::is_move_assignable_v<StyledText>);

TEST(StyledTextTest, ConstructFromStyledTextView) {

    StyledText original_styled_text{ L"0123456789" };
    original_styled_text.SetDefaultFont(Font{ L"default" });
    original_styled_text.SetDefaultTextColor(Color::Cyan());
    original_styled_text.SetDefaultTextBackColor(Color::Lime());

    original_styled_text.SetFontInRange(Font{ L"ranged" }, Range{ 2, 3 });
    original_styled_text.SetTextColorInRange(Color::Red(), Range{ 5, 3 });
    original_styled_text.SetTextBackColorInRange(Color::Blue(), Range{ 0, 5 });

    auto object = Create<InlineObject>();
    original_styled_text.AttachInlineObjectToRange(object, Range{ 4, 2 });

    StyledTextView view{ original_styled_text, Range{ 2, 6 } };

    StyledText new_styled_text{ view };
    ASSERT_EQ(new_styled_text.Text(), L"234567");
    ASSERT_EQ(new_styled_text.DefaultFont().family_name, L"default");
    ASSERT_EQ(new_styled_text.DefaultTextColor(), Color::Cyan());
    ASSERT_EQ(new_styled_text.DefaultTextBackColor(), Color::Lime());

    const auto& ranged_fonts = new_styled_text.RangedFonts();
    ASSERT_EQ(ranged_fonts.Count(), 1);
    ASSERT_EQ(ranged_fonts.begin()->Range(), Range(0, 3));
    ASSERT_EQ(ranged_fonts.begin()->Value().family_name, L"ranged");

    const auto& ranged_text_colors = new_styled_text.RangedTextColors();
    ASSERT_EQ(ranged_text_colors.Count(), 1);
    ASSERT_EQ(ranged_text_colors.begin()->Range(), Range(3, 3));
    ASSERT_EQ(ranged_text_colors.begin()->Value(), Color::Red());

    const auto& ranged_text_back_colors = new_styled_text.RangedTextBackColors();
    ASSERT_EQ(ranged_text_back_colors.Count(), 1);
    ASSERT_EQ(ranged_text_back_colors.begin()->Range(), Range(0, 3));
    ASSERT_EQ(ranged_text_back_colors.begin()->Value(), Color::Blue());

    const auto& inline_objects = new_styled_text.InlineObjects();
    ASSERT_EQ(inline_objects.Count(), 1);
    ASSERT_EQ(inline_objects.begin()->Range(), Range(2, 2));
    //the object will be cloned.
    ASSERT_NE(inline_objects.begin()->Object(), object);
}


TEST(StyledTextTest, SetTextInRange) {

    StyledText styled_text(L"Styled-Text");
    styled_text.SetFontInRange(Font{ L"font" }, Range{ 4, 3 });
    styled_text.SetTextColorInRange(Color::Red(), Range{ 4, 3 });
    styled_text.SetTextBackColorInRange(Color::Black(), Range{ 4, 3 });
    styled_text.AttachInlineObjectToRange(Create<InlineObject>(), Range{ 6, 1 });

    auto new_range = styled_text.SetTextInRange(L"ED--", Range{ 4, 3 });
    ASSERT_EQ(new_range, Range(4, 4));
    ASSERT_EQ(styled_text.Text(), L"StylED--Text");

    ASSERT_TRUE(styled_text.RangedFonts().IsEmpty());
    ASSERT_TRUE(styled_text.RangedTextColors().IsEmpty());
    ASSERT_TRUE(styled_text.RangedTextBackColors().IsEmpty());
    ASSERT_TRUE(styled_text.InlineObjects().IsEmpty());

    //Throw exception if the index of the range exceeds the length of the text.
    ASSERT_THROW(styled_text.SetTextInRange(L"tail", Range{ 13, 0 }), PreconditionError);

    //Insert text at the end.
    new_range = styled_text.SetTextInRange(L"tail", Range{ 12, 10 });
    ASSERT_EQ(new_range, Range(12, 4));
    ASSERT_EQ(styled_text.Text(), L"StylED--Texttail");
}


TEST(StyledTextTest, SetTextInRange_OldStyledText) {
    
    //The output argument will be clear.
    {
        StyledText old_styled_text{ L"0000" };
        old_styled_text.SetFontInRange(Font{ L"range" }, Range{ 0, 3 });
        old_styled_text.SetTextColorInRange(Color::Green(), Range{ 0, 3 });
        old_styled_text.SetTextBackColorInRange(Color::Gray(), Range{ 0, 3 });
        old_styled_text.AttachInlineObjectToRange(Create<InlineObject>(), Range{ 2, 1 });

        StyledText styled_text{ L"123" };
        styled_text.SetTextInRange(L"", {}, &old_styled_text);
        ASSERT_TRUE(old_styled_text.Text().empty());
        ASSERT_TRUE(old_styled_text.RangedFonts().IsEmpty());
        ASSERT_TRUE(old_styled_text.RangedTextColors().IsEmpty());
        ASSERT_TRUE(old_styled_text.RangedTextBackColors().IsEmpty());
        ASSERT_TRUE(old_styled_text.InlineObjects().IsEmpty());
    }

    {
        StyledText styled_text{ L"0123456789" };
        styled_text.SetDefaultFont(Font{ L"default" });
        styled_text.SetDefaultTextColor(Color::Cyan());
        styled_text.SetDefaultTextBackColor(Color::Lime());

        styled_text.SetFontInRange(Font{ L"range" }, Range{ 1, 8 });
        styled_text.SetTextColorInRange(Color::Red(), Range{ 2, 7 });
        styled_text.SetTextBackColorInRange(Color::Blue(), Range{ 3, 6 });

        auto object = Create<InlineObject>();
        styled_text.AttachInlineObjectToRange(object, Range{ 4, 2 });

        StyledText old_styled_text;
        styled_text.SetTextInRange(L"AAAAA", Range{ 3, 3 }, &old_styled_text);

        ASSERT_EQ(old_styled_text.Text(), L"345");
        ASSERT_EQ(old_styled_text.DefaultFont(), styled_text.DefaultFont());
        ASSERT_EQ(old_styled_text.DefaultTextColor(), styled_text.DefaultTextColor());
        ASSERT_EQ(old_styled_text.DefaultTextBackColor(), styled_text.DefaultTextBackColor());

        const auto& ranged_fonts = old_styled_text.RangedFonts();
        ASSERT_EQ(ranged_fonts.Count(), 1);
        ASSERT_EQ(ranged_fonts.begin()->Range(), Range(0, 3));
        ASSERT_EQ(ranged_fonts.begin()->Value().family_name, L"range");

        const auto& ranged_text_colors = old_styled_text.RangedTextColors();
        ASSERT_EQ(ranged_text_colors.Count(), 1);
        ASSERT_EQ(ranged_text_colors.begin()->Range(), Range(0, 3));
        ASSERT_EQ(ranged_text_colors.begin()->Value(), Color::Red());

        const auto& ranged_text_back_colors = old_styled_text.RangedTextBackColors();
        ASSERT_EQ(ranged_text_back_colors.Count(), 1);
        ASSERT_EQ(ranged_text_back_colors.begin()->Range(), Range(0, 3));
        ASSERT_EQ(ranged_text_back_colors.begin()->Value(), Color::Blue());

        const auto& inline_objects = old_styled_text.InlineObjects();
        ASSERT_EQ(inline_objects.Count(), 1);
        ASSERT_EQ(inline_objects.begin()->Range(), Range(1, 2));
        //The object won't be cloned.
        ASSERT_EQ(inline_objects.begin()->Object(), object);
    }
}


TEST(StyledTextTest, AppendText) {

    StyledText styled_text(L"StyledText");
    auto new_range = styled_text.AppendText(L"-append");
    ASSERT_EQ(new_range, Range(10, 7));
    ASSERT_EQ(styled_text.Text(), L"StyledText-append");
}


TEST(StyledTextTest, SetStyledTextInRange_Precondition) {

    StyledText slice;

    StyledText styled_text;
    ASSERT_THROW(styled_text.SetStyledTextInRange(slice.Clone(), Range{1, 0}), PreconditionError);
    ASSERT_THROW(
        styled_text.SetStyledTextInRange(slice.Clone(), Range{ 1, 10 }), 
        PreconditionError);
    ASSERT_NO_THROW(styled_text.SetStyledTextInRange(slice.Clone(), Range{ 0, 0 }));
    ASSERT_NO_THROW(styled_text.SetStyledTextInRange(slice.Clone(), Range{ 0, 10 }));
}


TEST(StyledTextTest, SetStyledTextInRange_Text) {

    auto test = [](
        const std::wstring& original_text,
        const std::wstring& slice_text,
        const Range& range,
        const std::wstring& expected_result,
        const Range& returned_range) {
    
        StyledText styled_text{ original_text };
        auto new_range = styled_text.SetStyledTextInRange(
            StyledText{ slice_text },
            range);
        return new_range == returned_range && styled_text.Text() == expected_result;
    };

    ASSERT_TRUE(test(L"", L"", Range(0, 0), L"", Range(0, 0)));
    ASSERT_TRUE(test(L"", L"", Range(0, 2), L"", Range(0, 0)));
    ASSERT_TRUE(test(L"", L"1", Range(0, 0), L"1", Range(0, 1)));
    ASSERT_TRUE(test(L"", L"12", Range(0, 10), L"12", Range(0, 2)));

    ASSERT_TRUE(test(L"01234", L"", Range(0, 0), L"01234", Range(0, 0)));
    ASSERT_TRUE(test(L"01234", L"", Range(0, 1), L"1234", Range(0, 0)));
    ASSERT_TRUE(test(L"01234", L"", Range(0, 10), L"", Range(0, 0)));
    ASSERT_TRUE(test(L"01234", L"", Range(2, 0), L"01234", Range(2, 0)));
    ASSERT_TRUE(test(L"01234", L"", Range(2, 5), L"01", Range(2, 0)));
    ASSERT_TRUE(test(L"01234", L"", Range(5, 0), L"01234", Range(5, 0)));
    ASSERT_TRUE(test(L"01234", L"", Range(5, 5), L"01234", Range(5, 0)));
    ASSERT_TRUE(test(L"01234", L"", Range(0, 50), L"", Range(0, 0)));
    ASSERT_TRUE(test(L"01234", L"A", Range(0, 0), L"A01234", Range(0, 1)));
    ASSERT_TRUE(test(L"01234", L"A", Range(2, 0), L"01A234", Range(2, 1)));
    ASSERT_TRUE(test(L"01234", L"AB", Range(5, 1), L"01234AB", Range(5, 2)));
    ASSERT_TRUE(test(L"01234", L"AB", Range(1, 3), L"0AB4", Range(1, 2)));
}


TEST(StyledTextTest, SetStyledTextInRange_DefaultFont) {

    //Ranged fonts won't change if the default fonts are equal.
    {
        StyledText slice{ L"ABC" };
        slice.SetDefaultFont(Font{ L"default" });

        StyledText styled_text{ L"012345" };
        styled_text.SetDefaultFont(Font{ L"default" });
        styled_text.SetStyledTextInRange(slice.Clone(), Range{ 2, 2 });
        ASSERT_TRUE(styled_text.RangedFonts().IsEmpty());
    }

    //The default font of slice will be set as a ranged font in the styled text.
    {
        StyledText slice{ L"ABC" }; 
        slice.SetDefaultFont(Font{ L"slice" });

        StyledText styled_text{ L"012345" };
        styled_text.SetDefaultFont(Font{ L"default" });
        styled_text.SetStyledTextInRange(slice.Clone(), Range{ 2, 2 });
        ASSERT_EQ(styled_text.RangedFonts().Count(), 1);
        ASSERT_EQ(styled_text.RangedFonts().begin()->Range(), Range(2, 3));
        ASSERT_EQ(styled_text.RangedFonts().begin()->Value().family_name, L"slice");
    }

    //The ranged font will override the default font of the slice.
    {
        StyledText slice{ L"ABCD" };
        slice.SetDefaultFont(Font{ L"slice" });
        slice.SetFontInRange(Font{ L"ranged" }, Range{ 2, 2 });

        //012345 -> 01ABCD45
        StyledText styled_text{ L"012345" };
        styled_text.SetDefaultFont(Font{ L"default" });
        styled_text.SetStyledTextInRange(slice.Clone(), Range{ 2, 2 });
        ASSERT_EQ(styled_text.RangedFonts().Count(), 2);

        auto iterator = styled_text.RangedFonts().begin();
        ASSERT_EQ(iterator->Range(), Range(2, 2));
        ASSERT_EQ(iterator->Value().family_name, L"slice");

        ++iterator;
        ASSERT_EQ(iterator->Range(), Range(4, 2));
        ASSERT_EQ(iterator->Value().family_name, L"ranged");
    }
}


TEST(StyledTextTest, SetStyledTextInRange_RangedFonts) {

    {
        StyledText slice{ L"AABB" };
        slice.SetFontInRange(Font{ L"A" }, Range{ 0, 2 });
        slice.SetFontInRange(Font{ L"B" }, Range{ 2, 2 });

        // 012345 -> 012AABB5
        StyledText styled_text{ L"012345" };
        styled_text.SetStyledTextInRange(slice.Clone(), Range{ 3, 2 });
        ASSERT_EQ(styled_text.RangedFonts().Count(), 2);

        auto iterator = styled_text.RangedFonts().begin();
        ASSERT_EQ(iterator->Range(), Range(3, 2));
        ASSERT_EQ(iterator->Value().family_name, L"A");

        ++iterator;
        ASSERT_EQ(iterator->Range(), Range(5, 2));
        ASSERT_EQ(iterator->Value().family_name, L"B");
    }
}


TEST(StyledTextTest, SetStyledTextInRange_InlineObjects) {

    StyledText slice{ L"OBJ" };
    auto object = Create<InlineObject>();
    slice.AttachInlineObjectToRange(object, Range{ 0, 3 });

    StyledText styled_text{ L"012345" };
    styled_text.SetStyledTextInRange(std::move(slice), Range{2, 2});
    ASSERT_EQ(styled_text.InlineObjects().Count(), 1);

    auto iterator = styled_text.InlineObjects().begin();
    ASSERT_EQ(iterator->Range(), Range(2, 3));
    //The object won't be cloned.
    ASSERT_EQ(iterator->Object(), object);
}


TEST(StyledTextTest, GetSubTextPreconditionError) {

    //Empty styled text.
    {
        StyledText styled_text;
        ASSERT_THROW(styled_text.GetSubText(Range{ 1, 0 }), PreconditionError);
        ASSERT_NO_THROW(styled_text.GetSubText(Range{ 0, 1 }));
    }

    //Non-empty styled text.
    {
        StyledText styled_text{ L"123" };
        ASSERT_THROW(styled_text.GetSubText(Range{ 4, 0 }), PreconditionError);
        ASSERT_NO_THROW(styled_text.GetSubText(Range{ 3, 2 }));
    }
}


TEST(StyledTextTest, GetSubText) {

    StyledText styled_text{ L"0123456789" };
    styled_text.SetDefaultFont(Font{ L"default-font" });
    styled_text.SetDefaultTextColor(Color::Red());
    styled_text.SetDefaultTextBackColor(Color::Green());

    styled_text.SetFontInRange(Font{ L"1" }, Range{ 0, 4 });
    styled_text.SetTextColorInRange(Color::Yellow(), Range{ 6, 4 });
    styled_text.SetTextBackColorInRange(Color::Gray(), Range{ 3, 4 });

    auto inline_object = Create<InlineObject>();
    styled_text.AttachInlineObjectToRange(inline_object, Range{ 4, 2 });

    {
        auto sub_text = styled_text.GetSubText(Range::FromIndexPair(2, 7));
        ASSERT_EQ(sub_text.Text(), L"23456");
        ASSERT_EQ(sub_text.DefaultFont(), styled_text.DefaultFont());
        ASSERT_EQ(sub_text.DefaultTextColor(), Color::Red());
        ASSERT_EQ(sub_text.DefaultTextBackColor(), Color::Green());

        //Ranged font
        ASSERT_FALSE(sub_text.RangedFonts().IsEmpty());
        const auto& font_item = *sub_text.RangedFonts().begin();
        ASSERT_EQ(font_item.Range(), Range(0, 2));
        ASSERT_EQ(font_item.Value().family_name, L"1");

        //Ranged text color picker
        ASSERT_FALSE(sub_text.RangedTextColors().IsEmpty());
        const auto& text_color_item = *sub_text.RangedTextColors().begin();
        ASSERT_EQ(text_color_item.Range(), Range(4, 1));
        ASSERT_EQ(text_color_item.Value(), Color::Yellow());

        //Ranged text back color picker
        ASSERT_FALSE(sub_text.RangedTextBackColors().IsEmpty());
        const auto& text_back_color_item = *sub_text.RangedTextBackColors().begin();
        ASSERT_EQ(text_back_color_item.Range(), Range(1, 4));
        ASSERT_EQ(text_back_color_item.Value(), Color::Gray());

        //Inline object
        ASSERT_FALSE(sub_text.InlineObjects().IsEmpty());
        ASSERT_EQ(sub_text.InlineObjects().begin()->Range(), Range(2, 2));
        //The object should be cloned.
        ASSERT_NE(sub_text.InlineObjects().begin()->Object(), inline_object);
    }
}


TEST(StyledTextTest, WriteToXML) {

    StyledText text;
    text.SetText(L"StyledText");
    text.SetDefaultFont(Font{ L"Default", 20.f, 400 });
    text.SetDefaultTextColor(Color{ 0, 0, 0, 1 });
    text.SetDefaultTextBackColor(Color{ 1, 1, 1, 0.5 });
    text.SetFontInRange(Font{ L"Ranged", 10.f, 500 }, Range{ 0, 6 });
    text.SetTextColorInRange(Color{ 1, 0, 0, 1 }, Range{ 0, 6 });
    text.SetTextColorInRange(Color{ 0, 1, 0, 1 }, Range{ 6, 4 });
    text.SetTextBackColorInRange(Color{ 0.5f, 0.5f, 0.5f, 0.5f }, Range{ 6, 4 });

    auto stream = MemoryStream::FromMemory(0);
    XMLWriter writer{ stream };
    text.WriteToXML(writer);
    writer.Flush();

    std::string_view expected =
        R"(<StyledText>)"
        R"(<Text><![CDATA[StyledText]]></Text>)"
        R"(<DefaultTextStyle>)"
        R"(<Font><Font FamilyName="Default" Size="20.000000" Weight="400" )"
        R"(Style="Normal" HasUnderline="false" /></Font>)"
        R"(<TextColor><Color R="0.000000" G="0.000000" B="0.000000" A="1.000000" /></TextColor>)"
        R"(<TextBackColor><Color R="1.000000" G="1.000000" B="1.000000" A="0.500000" />)"
        R"(</TextBackColor>)"
        R"(</DefaultTextStyle>)"
        R"(<RangedTextStyle>)"
        R"(<RangedFonts><RangedFontItem>)"
        R"(<Range Index="0" Length="6" />)"
        R"(<Font FamilyName="Ranged" Size="10.000000" Weight="500" )"
        R"(Style="Normal" HasUnderline="false" />)"
        R"(</RangedFontItem></RangedFonts>)"
        R"(<RangedTextColors>)"
        R"(<RangedColorItem>)"
        R"(<Range Index="0" Length="6" />)"
        R"(<Color R="1.000000" G="0.000000" B="0.000000" A="1.000000" />)"
        R"(</RangedColorItem>)"
        R"(<RangedColorItem>)"
        R"(<Range Index="6" Length="4" />)"
        R"(<Color R="0.000000" G="1.000000" B="0.000000" A="1.000000" />)"
        R"(</RangedColorItem>)"
        R"(</RangedTextColors>)"
        R"(<RangedTextBackColors>)"
        R"(<RangedColorItem>)"
        R"(<Range Index="6" Length="4" />)"
        R"(<Color R="0.500000" G="0.500000" B="0.500000" A="0.500000" />)"
        R"(</RangedColorItem>)"
        R"(</RangedTextBackColors>)"
        R"(<InlineObjects />)"
        R"(</RangedTextStyle>)"
        R"(</StyledText>)";

    auto buffer = stream.GetBuffer();
    std::string_view actual{
        reinterpret_cast<const char*>(buffer.data()),
        buffer.size()
    };
    ASSERT_EQ(expected, actual);
}


TEST(StyledTextTest, ReadFromXML) {

    constexpr auto deserialize = [](std::string_view xml) {
        XMLReader reader{ Stream::CreateOnMemory(xml.data(), xml.size()) };
        StyledText text;
        text.ReadFromXML(reader);
        return text;
    };

    ASSERT_THROW(deserialize("<StyledText />"), XMLError);
    ASSERT_THROW(deserialize("<StyledText></StyledText>"), XMLError);
}


TEST(StyledTextTest, ReadFromXML_Text) {

    constexpr auto deserialize = [](std::string_view text_xml) {

        std::string xml("<StyledText>");
        xml += text_xml;
        xml += R"(
            <DefaultTextStyle>
                <Font>
                    <Font FamilyName="Default" Size="10.000000" Weight="400" 
                        Style="Normal" HasUnderline="false" />
                </Font>
                <TextColor>
                    <Color R="0.000000" G="0.000000" B="0.000000" A="1.000000" />
                </TextColor>
                <TextBackColor>
                    <Color R="0.000000" G="0.000000" B="0.000000" A="0.100000" />
                </TextBackColor>
            </DefaultTextStyle>
            <RangedTextStyle>
                <RangedFonts />
                <RangedTextColors />
                <RangedTextBackColors />
                <InlineObjects />
            </RangedTextStyle>
        </StyledText>)";

        XMLReader reader{ MemoryStream::FromMemory(xml.data(), xml.size()) };
        StyledText text;
        text.ReadFromXML(reader);
        return text;
    };

    //Empty text with self-closing tag.
    {
        auto text = deserialize("<Text />");
        ASSERT_EQ(text.Text(), L"");
    }

    //Empty text with start and end tags.
    {
        auto text = deserialize("<Text></Text>");
        ASSERT_EQ(text.Text(), L"");
    }

    //Empty text with CDATA
    {
        auto text = deserialize("<Text><![CDATA[]]></Text>");
        ASSERT_EQ(text.Text(), L"");
    }

    //Text in tags
    {
        auto text = deserialize("<Text>ab&#x20;c</Text>");
        ASSERT_EQ(text.Text(), L"ab c");
    }

    //Text in CDATA
    {
        auto text = deserialize("<Text><![CDATA[a  b c]]></Text>");
        ASSERT_EQ(text.Text(), L"a  b c");
    }
}