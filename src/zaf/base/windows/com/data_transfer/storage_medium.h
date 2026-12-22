#pragma once

/**
@file
    Defines the `zaf::StorageMedium` class.
*/

#include <objidl.h>
#include <zaf/base/non_copyable.h>
#include <zaf/base/windows/com/data_transfer/storage_medium_type.h>
#include <zaf/base/windows/global_mem.h>
#include <zaf/base/windows/global_mem_view.h>

namespace zaf {

/**
Represents a storage medium used to transfer data.

@details
    This class is a wrapper for the `STGMEDIUM` structure and manages the lifetime of the 
    underlying storage medium.
*/
class StorageMedium : NonCopyable {
public:
    /**
    Creates a storage medium from the specified `GlobalMem` instance.

    @param global_mem
        The `GlobalMem` instance to create the storage medium from. Its ownership will be 
        transferred to the returned storage medium.

    @pre 
        The `global_mem` is not null.

    @return
        The created `StorageMedium` instance, whose type is `StorageMediumType::GlobalMem`.

    @throw zaf::PreconditionError
    */
    static StorageMedium FromGlobalMem(GlobalMem global_mem);

public:
    /**
    Constructs an empty instance.
    */
    StorageMedium() noexcept = default;

    /**
    Constructs an instance from the specified `STGMEDIUM` structure.

    @param inner
        The `STGMEDIUM` structure to wrap. Its ownership will be transferred to this instance.
    */
    explicit StorageMedium(const STGMEDIUM& inner) noexcept;

    /**
    Destructs the instance, frees the managed `STGMEDIUM` structure.

    @details
        `ReleaseStgMedium` is called to free the managed `STGMEDIUM` structure.
    */
    ~StorageMedium();

    /**
    Constructs an instance by moving from another instance.
    
    @param other
        The other instance to move from. Its ownership of the managed `STGMEDIUM` structure will be 
        transferred to this instance.
    */
    StorageMedium(StorageMedium&& other) noexcept;

    /**
    Assigns the instance by moving from another instance.

    @param other
        The other instance to move from. Its ownership of the managed `STGMEDIUM` structure will be 
        transferred to this instance.

    @return
        The current instance after assignment.
    */
    StorageMedium& operator=(StorageMedium&& other) noexcept;

    /**
    Resets the managed `STGMEDIUM` structure to a new one, frees the original one.

    @param new_inner
        The new `STGMEDIUM` structure to set. Its ownership will be transferred to this instance.
    */
    void Reset(const STGMEDIUM& new_inner = {}) noexcept;

    /**
    Detaches the managed `STGMEDIUM` structure and sets the current instance to empty.

    @return
        The detached `STGMEDIUM` structure. Its ownership is transferred to the caller, callers 
        must free it manually.
    */
    [[nodiscard]]
    STGMEDIUM Detach() noexcept;

    /**
    Gets the managed `STGMEDIUM` structure.

    @return
        The managed `STGMEDIUM` structure. Its ownership is not transferred.
    */
    const STGMEDIUM& Inner() const noexcept;

    /**
    Gets the type of the storage medium.

    @return
        The type of the storage medium.
    */
    StorageMediumType Type() const noexcept;

    /**
    Gets a view of the underlying global memory if the storage medium is of type 
    `StorageMediumType::GlobalMem`.

    @return
        A `zaf::GlobalMemView` that accesses the underlying global memory. It is null if the 
        storage medium is not of type `StorageMediumType::GlobalMem`, or if the underlying 
        `HGLOBAL` is null.
    */
    GlobalMemView AsGlobalMem() const noexcept;

private:
    STGMEDIUM inner_{};
};

}