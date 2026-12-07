#pragma once

#include <dwrite.h>
#include <string_view>
#include <zaf/base/windows/com/com_ptr.h>
#include <zaf/graphic/dwrite/font_collection.h>
#include <zaf/graphic/dwrite/text_format.h>
#include <zaf/graphic/dwrite/text_format_properties.h>
#include <zaf/graphic/dwrite/text_inline_object.h>
#include <zaf/graphic/dwrite/text_layout.h>
#include <zaf/graphic/size.h>

namespace zaf::dwrite {

class DirectWriteFactory {
public:
    static DirectWriteFactory FromPtr(COMPtr<IDWriteFactory> ptr);

public:
    const COMPtr<IDWriteFactory>& Ptr() const noexcept;

    TextFormat CreateTextFormat(const TextFormatProperties& properties);

    TextLayout CreateTextLayout(
        std::wstring_view text,
        const TextFormat& text_format,
        const Size& layout_size);

    FontCollection GetSystemFontCollection();

    TextInlineObject CreateEllipsisTrimmingSign(const TextFormat& text_format);

protected:
    explicit DirectWriteFactory(COMPtr<IDWriteFactory> ptr) noexcept;

private:
    COMPtr<IDWriteFactory> ptr_;
};

}
