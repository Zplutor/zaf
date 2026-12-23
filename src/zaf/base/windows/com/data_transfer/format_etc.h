#pragma once

/**
@file
    Defines the `zaf::FormatEtc` class.
*/

#include <objidl.h>
#include <compare>
#include <zaf/base/windows/clipboard/clipboard_format.h>
#include <zaf/base/windows/com/data_transfer/data_aspect.h>
#include <zaf/base/windows/com/data_transfer/storage_medium_type.h>

namespace zaf {

/**
Represents an enhanced clipboard format that encompasses additional information about the data.

@details
    This class is a wrapper around the `FORMATETC` structure defined in the Windows API.
*/
class FormatEtc {
public:
    /**
    Constructs an instance with default values.

    @details
        The instance has the following default values:
        - Format: `zaf::ClipboardFormat::Indeterminate`
        - Medium types: `zaf::StorageMediumType::Null`
        - Aspect: `zaf::DataAspect::Content`
        - Aspect index: `-1`
    */
    FormatEtc() noexcept;

    /**
    Constructs an instance with the specified clipboard format.

    @param format
        The clipboard format to be set in the instance.

    @details
        The other fields of the instance are set to the following default values:
        - Medium types: `zaf::StorageMediumType::GlobalMem`
        - Aspect: `zaf::DataAspect::Content`
        - Aspect index: `-1`
    */
    explicit FormatEtc(ClipboardFormat format) noexcept;

    /**
    Constructs an instance with the specified clipboard format and medium type.

    @param format
        The clipboard format to be set in the instance.

    @param medium_type
        The medium type to be set in the instance.

    @details
        The other fields of the instance are set to the following default values:
        - Aspect: `zaf::DataAspect::Content`
        - Aspect index: `-1`
    */
    FormatEtc(ClipboardFormat format, StorageMediumType medium_type) noexcept;

    /**
    Constructs an instance from the specified `FORMATETC` structure.

    @param inner
        The `FORMATETC` structure to be wrapped by this instance.
    */
    explicit FormatEtc(const FORMATETC& inner) noexcept;

    FormatEtc(const FormatEtc&) noexcept = default;
    FormatEtc& operator=(const FormatEtc&) noexcept = default;

    ClipboardFormat Format() const noexcept;
    void SetFormat(ClipboardFormat format) noexcept;

    StorageMediumTypeSet MediumTypes() const noexcept;
    void SetMediumTypes(StorageMediumTypeSet medium_types) noexcept;

    DataAspect Aspect() const noexcept;
    void SetAspect(DataAspect aspect) noexcept;

    int AspectIndex() const noexcept;
    void SetAspectIndex(int index) noexcept;

    /**
    Gets the underlying `FORMATETC` structure.

    @return
        The underlying `FORMATETC` structure.
    */
    const FORMATETC& Inner() const noexcept;

    /**
    Checks whether the underlying `FORMATETC` structure is equal to the specified `FORMATETC`
    structure.

    @param format_etc
        The `FORMATETC` structure to compare with.

    @return
        True if two `FORMATETC` structures are equal; otherwise, false. Two `FORMATETC` 
        structures are considered equal if all of their fields are equal.
    */
    bool Equals(const FORMATETC& format_etc) const noexcept;

    friend bool operator==(const FormatEtc& format1, const FormatEtc& format2) noexcept;

    friend std::strong_ordering operator<=>(
        const FormatEtc& format1, 
        const FormatEtc& format2) noexcept;

private:
    FORMATETC inner_{};
};

}
