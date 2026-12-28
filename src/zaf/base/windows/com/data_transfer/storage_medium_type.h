#pragma once

/**
@file
    Defines the `zaf::StorageMediumType` enum and the `zaf::StorageMediumTypeSet` class.
*/

#include <ObjIdl.h>

namespace zaf {

/**
Represents the type of a storage medium.

@details
    The values of this enum are the same as the `TYMED` enumeration defined in the Windows API.
    Although the `TYMED` enumeration is defined as a bit mask, the values of this enum are not able
    to combine using bitwise operations. To represent multiple storage medium types, use the 
    `zaf::StorageMediumTypeSet` class instead. This design aims to distinguish between a single
    storage medium type and a set of storage medium types, and to eliminate the ambiguity when
    using related APIs.

@see zaf::StorageMediumTypeSet
*/
enum class StorageMediumType : DWORD {

    /**
    The storage medium is empty.
    */
    Null = TYMED_NULL,

    /**
    The storage medium is a global memory.
    */
    GlobalMem = TYMED_HGLOBAL,

    /**
    The storage medium is a file.
    */
    File = TYMED_FILE,
};


/**
Represents a set of storage medium types.

@details
    This class is not a traditional set container, but a simple wrapper around a bit mask value of
    the `TYMED` enumeration. It provides interfaces to combine multiple storage medium types and to
    check whether a specific storage medium type is contained in the set.
   
@see zaf::StorageMediumType
*/
class StorageMediumTypeSet {
public:
    /**
    Constructs an empty set of storage medium types.
    */
    StorageMediumTypeSet() noexcept = default;

    /**
    Constructs a set of storage medium types from the specified `DWORD` value.

    @param value
        The `DWORD` value representing the set of storage medium types.
    */
    explicit StorageMediumTypeSet(DWORD value) noexcept;

    /**
    Constructs a set of storage medium types from the specified initializer list.

    @param types
        The initializer list containing the storage medium types to be added to the set.
    */
    StorageMediumTypeSet(std::initializer_list<StorageMediumType> types) noexcept;

    ~StorageMediumTypeSet() = default;

    StorageMediumTypeSet(const StorageMediumTypeSet&) = default;
    StorageMediumTypeSet& operator=(const StorageMediumTypeSet&) = default;

    /**
    Adds the specified storage medium type to the set.

    @param type
        The storage medium type to be added.
    */
    void Add(StorageMediumType type) noexcept;

    /**
    Removes the specified storage medium type from the set.

    @param type
        The storage medium type to be removed.
    */
    void Remove(StorageMediumType type) noexcept;

    /**
    Checks whether the specified storage medium type is contained in the set.

    @param type
        The storage medium type to be checked.

    @return
        True if the set contains the specified storage medium type; otherwise, false.
    */
    bool Contains(StorageMediumType type) const noexcept;

    /**
    Checks whether this set of storage medium types intersects with another set.

    @param other
        The other set of storage medium types to check.

    @return
        True if the two sets intersect; otherwise, false.
    */
    bool Intersects(StorageMediumTypeSet other) const noexcept;

    /**
    Converts the set of storage medium types to a `DWORD` value.

    @return
        The `DWORD` value representing the set of storage medium types.   
    */
    explicit operator DWORD() const noexcept;

    friend auto operator<=>(StorageMediumTypeSet, StorageMediumTypeSet) noexcept = default;

private:
    DWORD value_{};
};

}