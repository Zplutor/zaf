#pragma once

/**
@file
    Defines the `zaf::FormatEtc` class.
*/

#include <objidl.h>
#include <zaf/base/windows/clipboard/clipboard_format.h>
#include <zaf/base/windows/com/data_transfer/data_aspect.h>
#include <zaf/base/windows/com/data_transfer/storage_medium_type.h>

namespace zaf {

/**
Represents an enhanced clipboard format that encompasses additional information about the data.

@details
    This class is a wrapper around the `FORMATETC` structure defined in the Windows API.

    `FormatType()`, `Aspect()` and `AspectIndex()` together are the format identifier that describe
    a logical data format. Two `FormatEtc` instances are considered having the same format if these
    three fields are equal.
    
    `MediumTypes()` indicates a set of storage medium types that the format supports. Two
    `FormatEtc` instances are considered compatible if their format identifiers are equal and their
    medium types have at least one common type.

    The target device field of the underlying `FORMATETC` structure is not used in this class yet.
*/
class FormatEtc {
public:
    /**
    Constructs an instance with default values.

    @details
        The instance has the following default values:
        - FormatType: `zaf::ClipboardFormat::Indeterminate`
        - Aspect: `zaf::DataAspect::Content`
        - AspectIndex: `-1`
        - MediumTypes: `zaf::StorageMediumType::Null`
    */
    FormatEtc() noexcept;

    /**
    Constructs an instance with the specified clipboard format.

    @param format
        The clipboard format to be set in the instance.

    @details
        The other fields of the instance are set to the following default values:
        - Aspect: `zaf::DataAspect::Content`
        - AspectIndex: `-1`
        - MediumTypes: `zaf::StorageMediumType::GlobalMem`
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
        - AspectIndex: `-1`
    */
    FormatEtc(ClipboardFormat format, StorageMediumType medium_type) noexcept;

    /**
    Constructs an instance from the specified `FORMATETC` structure.

    @param inner
        The `FORMATETC` structure to be wrapped by this instance.
    */
    explicit FormatEtc(const FORMATETC& inner) noexcept;

    /**
    Constructs an instance by copying from another instance.

    @param other
        The other instance to copy from.
    */
    FormatEtc(const FormatEtc& other) noexcept = default;

    /**
    Assigns the instance by copying from another instance.

    @param other
        The other instance to copy from.

    @return
        The current instance after assignment.
    */
    FormatEtc& operator=(const FormatEtc& other) noexcept = default;

    /**
    Gets the clipboard format type.

    @return
        The clipboard format type of this instance.
    */
    ClipboardFormat FormatType() const noexcept;

    /**
    Sets the clipboard format type.

    @param format
        The clipboard format type to set.
    */
    void SetFormatType(ClipboardFormat format) noexcept;

    /**
    Gets the data aspect.

    @return
        The data aspect of this instance.
    */
    DataAspect Aspect() const noexcept;

    /**
    Sets the data aspect.

    @param aspect
        The data aspect to set.
    */
    void SetAspect(DataAspect aspect) noexcept;

    /**
    Gets the aspect index.

    @return
        The aspect index of this instance.
    */
    int AspectIndex() const noexcept;

    /**
    Sets the aspect index.

    @param index
        The aspect index to set.
    */
    void SetAspectIndex(int index) noexcept;

    /**
    Gets the supported storage medium types.

    @return
        The set of storage medium types supported by this instance.
    */
    StorageMediumTypeSet MediumTypes() const noexcept;

    /**
    Sets the supported storage medium types.

    @param medium_types
        The set of storage medium types to set.
    */
    void SetMediumTypes(StorageMediumTypeSet medium_types) noexcept;

    /**
    Gets the underlying `FORMATETC` structure.

    @return
        The underlying `FORMATETC` structure.
    */
    const FORMATETC& Inner() const noexcept;

    /**
    Determines whether this instance has the same format as another instance.

    @param other
        The other instance to compare with.

    @return
        True if the two instances' `FormatType()`, `Aspect()` and `AspectIndex()` are equal;
        otherwise, false.
    */
    bool HasSameFormatAs(const FormatEtc& other) const noexcept;

    /**
    Determines whether this instance has the same format as another `FORMATETC` structure.

    @param other
        The other `FORMATETC` structure to compare with.

    @return
        True if the `FormatType()`, `Aspect()` and `AspectIndex()` of this instance are equal to 
        the corresponding fields of the `other` structure; otherwise, false.
    */
    bool HasSameFormatAs(const FORMATETC& other) const noexcept;

    /**
    Determines whether this instance is compatible with another instance.

    @param other
        The other instance to compare with.

    @return
        True if `HasSameFormatAs()` returns true and the two instances' `MediumTypes()` have at 
        least one common type;
    */
    bool IsCompatibleWith(const FormatEtc& other) const noexcept;
    
    /**
    Determines whether this instance is compatible with another `FORMATETC` structure.

    @param other
        The other `FORMATETC` structure to compare with.

    @return
        True if `HasSameFormatAs()` returns true, and the `MediumTypes()` of this instance and the
        `typmed` of `other` structure have at least one common type;
    */
    bool IsCompatibleWith(const FORMATETC& other) const noexcept;

private:
    FORMATETC inner_{};
};

}
