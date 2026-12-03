#pragma once

#include <dwrite.h>
#include <memory>
#include <string>
#include <optional>
#include <zaf/base/error/precondition_error.h>
#include <zaf/base/windows/com_ptr.h>
#include <zaf/graphic/dwrite/font_family.h>
#include <zaf/internal/enumerator.h>

namespace zaf::dwrite {

/**
 Encapsulates a set of fonts, such as the set of fonts installed on the system, or the set of fonts
 in a particular directory.

 The font collection can be used to discover what font families and fonts are available, and to
 obtain some metadata about the fonts.
 */
class FontCollection {
public:
    typedef internal::ComContainerEnumerator<FontCollection, FontFamily> Enumerator;

public:
    explicit FontCollection(COMPtr<IDWriteFontCollection> ptr) : ptr_(std::move(ptr)) {
        ZAF_EXPECT(ptr_);
    }

    const COMPtr<IDWriteFontCollection>& Ptr() const noexcept {
        return ptr_;
    }

    /**
     Gets the number of font families in the collection.
     */
    std::size_t GetFontFamilyCount() const {
        return Ptr()->GetFontFamilyCount();
    }

    /**
     Creates a font family object given a zero-based font family index.

     @param index
         Zero-based index of font family.

     @param error_code
         An output parameter indicating the error, if any.

     @return
         Return nullptr if error occurs.
     */
    FontFamily GetFontFamily(std::size_t index) const;

    /**
     Finds the font family with the specified family name.

     @param family_name
         The name of font family.

     @param error_code
         An output parameter indicating the error, if any.

     @return
         The font family if it is found; otherwise `std::nullopt`.
     */
    std::optional<FontFamily> FindFontFamily(const std::wstring& family_name) const;

    /**
     Get an enumerator for font families.
     */
    Enumerator GetEnumerator() const;

private:
    COMPtr<IDWriteFontCollection> ptr_;
};

}