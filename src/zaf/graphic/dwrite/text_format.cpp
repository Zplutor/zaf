#include <zaf/graphic/dwrite/text_format.h>
#include <zaf/base/windows/com/com_error.h>

namespace zaf::dwrite {

TextTrimming TextFormat::GetTextTrimming() const {

    TextTrimming result;
    COMPtr<IDWriteInlineObject> trimming_sign;
    HRESULT hresult = Ptr()->GetTrimming(&result.Inner(), trimming_sign.Reset());
    ZAF_THROW_IF_COM_ERROR(hresult);

    result.SetSign(TextInlineObject::FromPtr(std::move(trimming_sign)));
    return result;
}


void TextFormat::SetTextTrimming(const TextTrimming& trimming) {

    const auto& sign = trimming.Sign();
    auto sign_inline_object = sign ? sign->Ptr().Inner() : nullptr;
    HRESULT hresult = Ptr()->SetTrimming(&trimming.Inner(), sign_inline_object);
    ZAF_THROW_IF_COM_ERROR(hresult);
}


LineSpacing TextFormat::GetLineSpacing() const {

    DWRITE_LINE_SPACING_METHOD method{};
    float line_height{};
    float baseline{};

    HRESULT hresult = Ptr()->GetLineSpacing(&method, &line_height, &baseline);
    ZAF_THROW_IF_COM_ERROR(hresult);
    
    return LineSpacing{ static_cast<LineSpacingMethod>(method), line_height, baseline };
}


void TextFormat::SetLineSpacing(const LineSpacing& line_spacing) {

    HRESULT hresult = Ptr()->SetLineSpacing(
        static_cast<DWRITE_LINE_SPACING_METHOD>(line_spacing.Method()),
        line_spacing.LineHeight(),
        line_spacing.HeightAboveBaseline());

    ZAF_THROW_IF_COM_ERROR(hresult);
}

}