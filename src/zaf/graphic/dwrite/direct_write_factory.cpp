#include <zaf/graphic/dwrite/direct_write_factory.h>
#include <zaf/base/error/precondition_error.h>
#include <zaf/base/windows/com/com_error.h>

namespace zaf::dwrite {

DirectWriteFactory DirectWriteFactory::FromPtr(COMPtr<IDWriteFactory> ptr) {
    ZAF_EXPECT(ptr);
    return DirectWriteFactory{ std::move(ptr) };
}


DirectWriteFactory::DirectWriteFactory(COMPtr<IDWriteFactory> ptr) noexcept :
    ptr_(std::move(ptr)) {

}


const COMPtr<IDWriteFactory>& DirectWriteFactory::Ptr() const noexcept {
    return ptr_;
}


TextFormat DirectWriteFactory::CreateTextFormat(const TextFormatProperties& properties) {

    COMPtr<IDWriteTextFormat> ptr;
    HRESULT hresult = Ptr()->CreateTextFormat(
        properties.font_family_name.c_str(),
        properties.font_collection ? properties.font_collection->Ptr().Inner() : nullptr,
        static_cast<DWRITE_FONT_WEIGHT>(properties.font_weight),
        static_cast<DWRITE_FONT_STYLE>(properties.font_style),
        DWRITE_FONT_STRETCH_NORMAL,
        properties.font_size,
        properties.locale_name.c_str(),
        ptr.Reset());

    ZAF_THROW_IF_COM_ERROR(hresult);
    return TextFormat::FromPtr(std::move(ptr));
}


TextLayout DirectWriteFactory::CreateTextLayout(
    std::wstring_view text,
    const TextFormat& text_format,
    const Size& layout_size) {

    COMPtr<IDWriteTextLayout> ptr;
    HRESULT hesult = Ptr()->CreateTextLayout(
        text.data(),
        static_cast<UINT32>(text.length()),
        text_format.Ptr().Inner(),
        layout_size.width,
        layout_size.height,
        ptr.Reset());

    ZAF_THROW_IF_COM_ERROR(hesult);
    return TextLayout::FromPtr(std::move(ptr));
}


FontCollection DirectWriteFactory::GetSystemFontCollection() {

    COMPtr<IDWriteFontCollection> ptr;
    HRESULT hresult = Ptr()->GetSystemFontCollection(ptr.Reset());

    ZAF_THROW_IF_COM_ERROR(hresult);
    return FontCollection::FromPtr(std::move(ptr));
}


TextInlineObject DirectWriteFactory::CreateEllipsisTrimmingSign(const TextFormat& text_format) {

    COMPtr<IDWriteInlineObject> ptr;
    HRESULT hresult = Ptr()->CreateEllipsisTrimmingSign(
        text_format.Ptr().Inner(),
        ptr.Reset());

    ZAF_THROW_IF_COM_ERROR(hresult);
    return TextInlineObject::FromPtr(std::move(ptr));
}

}
