#pragma once

#include <dwrite.h>
#include <cstdint>
#include <memory>
#include <zaf/base/error/precondition_error.h>
#include <zaf/base/windows/com_ptr.h>
#include <zaf/graphic/dwrite/font_style.h>

namespace zaf::dwrite {

class FontFamily;

class FontFace {
public:
    explicit FontFace(COMPtr<IDWriteFont> ptr) : ptr_(std::move(ptr)) {
        ZAF_EXPECT(ptr_);
    }

    const COMPtr<IDWriteFont>& Ptr() const noexcept {
        return ptr_;
    }

    const FontFamily GetFontFamily() const;

    int GetWeight() const {
        return Ptr()->GetWeight();
    }

    FontStyle GetStyle() const {
        return static_cast<FontStyle>(Ptr()->GetStyle());
    }

    bool HasCharacter(std::uint32_t unicode_character) const {
        BOOL has_character = FALSE;
        Ptr()->HasCharacter(unicode_character, &has_character);
        return has_character != FALSE;
    }

    bool IsSymbolFont() const {
        return Ptr()->IsSymbolFont() != FALSE;
    }

private:
    COMPtr<IDWriteFont> ptr_;
};

}