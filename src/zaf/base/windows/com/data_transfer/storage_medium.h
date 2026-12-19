#pragma once

/**
@file
    Defines the `zaf::StorageMedium` class.
*/

#include <objidl.h>
#include <functional>
#include <string_view>
#include <zaf/base/windows/com/data_transfer/storage_medium_type.h>
#include <zaf/base/windows/global_mem.h>

namespace zaf {

/**
Represents a storage medium used to transfer data.

@details
    This class is a wrapper for the `STGMEDIUM` structure and manages the lifetime of the 
    underlying storage medium.
*/
class StorageMedium {
public:
    /**
    Creates a medium from specified string, using movable global memory as storage.
    */
    static StorageMedium FromString(std::wstring_view string);
    static StorageMedium FromGlobalMem(GlobalMem global_mem);

public:
    /**
    Constructs an empty instance.
    */
    StorageMedium() noexcept = default;

    /**
    Constructs a instance from the specified `STGMEDIUM` structure.

    @param inner
        The `STGMEDIUM` structure to wrap. The ownership of the storage medium will be transferred
        to this instance.

    @throw std::bad_alloc
    */
    explicit StorageMedium(const STGMEDIUM& inner);

    ~StorageMedium();

    StorageMedium(const StorageMedium& other);
    StorageMedium& operator=(const StorageMedium& other);

    StorageMedium(StorageMedium&& other);
    StorageMedium& operator=(StorageMedium&& other);

    StorageMediumType Type() const {
        return static_cast<StorageMediumType>(inner_.tymed);
    }

    void Reset(const STGMEDIUM& new_inner = {});

    [[nodiscard]]
    STGMEDIUM Detach();

    const STGMEDIUM& Inner() const {
        return inner_;
    }

    void VisitGlobalMem(const std::function<void(const GlobalMem&)>& visitor) const;

    /**
    Gets string from global memory.

    @throw std::bad_alloc

    @throw zaf::PreconditionError
        The storage medium type is not global memory.

    @throw zaf::Win32Error
        Fails to get string from global memory.

    @throw zaf::InvalidDataError
        The content in global memory is not a valid string.
    */
    std::wstring ToString() const;

private:
    STGMEDIUM inner_{};
};

}