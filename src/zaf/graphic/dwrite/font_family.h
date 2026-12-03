#pragma once

#include <dwrite.h>
#include <cstdint>
#include <memory>
#include <zaf/base/error/precondition_error.h>
#include <zaf/base/windows/com_ptr.h>
#include <zaf/graphic/dwrite/font_face.h>
#include <zaf/graphic/dwrite/localized_strings.h>

namespace zaf::dwrite {

class FontCollection;

/**
 Represents a family of related fonts.
 */
class FontFamily {
public:
    explicit FontFamily(COMPtr<IDWriteFontFamily> ptr) : ptr_(std::move(ptr)) {
        ZAF_EXPECT(ptr_);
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

private:
    COMPtr<IDWriteFontFamily> ptr_;
};

}