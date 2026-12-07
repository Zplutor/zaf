#pragma once

#include <dwrite.h>
#include <cstdint>
#include <memory>
#include <zaf/base/error/precondition_error.h>
#include <zaf/base/windows/com/com_ptr.h>
#include <zaf/graphic/dwrite/font_face.h>
#include <zaf/graphic/dwrite/localized_strings.h>

namespace zaf::dwrite {

class FontCollection;

/**
 Represents a family of related fonts.
 */
class FontFamily {
public:
    static FontFamily FromPtr(COMPtr<IDWriteFontFamily> ptr) {
        ZAF_EXPECT(ptr);
        return FontFamily{ std::move(ptr) };
    }

    const COMPtr<IDWriteFontFamily>& Ptr() const noexcept {
        return ptr_;
    }

    /**
     Get the font collection that contains the fonts.
     */
    FontCollection GetFontCollection() const;

    /**
     Get the number of fonts.
     */
    std::size_t GetFontCount() const {
        return Ptr()->GetFontCount();
    }

    /**
     Gets a font given its zero-based index.

     @param index
         Zero-based index of the font in the font family.
     */
    FontFace GetFont(std::size_t index) const;

    /**
     Get a localized strings object that contains the family names for the font family, indexed by locale name.
     */
    LocalizedStrings GetFamilyNames() const;

protected:
    explicit FontFamily(COMPtr<IDWriteFontFamily> ptr) noexcept : ptr_(std::move(ptr)) { }

private:
    COMPtr<IDWriteFontFamily> ptr_;
};

}