#pragma once

/**
@file
    Defines the `zaf::GlobalMem` class and related facilities.
*/

#include <Windows.h>
#include <string_view>
#include <zaf/base/flags_enum.h>
#include <zaf/base/non_copyable.h>

namespace zaf {

/**
GlobalMem flags control how the memory will be allocated.
*/
enum class GlobalMemFlags {

    /**
    No flags are specified.
    */
    None = 0,

    /**
    Do not initialize the memory contents to zero.
    */
    NoZeroInit = 1,
};

ZAF_ENABLE_FLAGS_ENUM(GlobalMemFlags);


/**
Represents a lock to a `zaf::GlobalMem` instance, providing access to the memory buffer of the 
GlobalMem.

@tparam POINTER_TYPE
    The type of the pointer to the locked memory. Must be `LPVOID` or `LPCVOID`.
*/
template<typename POINTER_TYPE>
class GlobalMemLock : NonCopyable {
public:
    /**
    Constructs an instance with the specified `HGLOBAL` and the pointer to the locked memory.

    @param handle
        The `HGLOBAL` handle.

    @param pointer
        The pointer returned by `GlobalLock()`.
    */
    GlobalMemLock(HGLOBAL handle, POINTER_TYPE pointer) noexcept;

    /**
    Destructs the instance, unlocks the memory pointer.
    */
    ~GlobalMemLock();

    /**
    Constructs an instance by moving from another instance.
    */
    GlobalMemLock(GlobalMemLock&& other) noexcept;

    /**
    Assigns the instance by moving from another instance.
    */
    GlobalMemLock& operator=(GlobalMemLock&& other) noexcept;

    /**
    Gets the pointer to the locked memory.

    @return
        The pointer to the locked memory.
    */
    POINTER_TYPE Pointer() const noexcept;

private:
    void Reset() noexcept;

private:
    HGLOBAL handle_{};
    POINTER_TYPE pointer_{};
};


/**
An encapsulation class for the `HGLOBAL`.
*/
class GlobalMem : NonCopyable {
public:
    /**
    Creates an instance by allocating a fixed memory with the specified size.

    @param size
        The size of the memory to allocate, in bytes. It can be zero.

    @param flags
        The flags that control how the memory is allocated.

    @return
        A fixed memory instance. The actual size of the instance may be larger than the requested
        size.

    @post
        The returned instance is not null.

    @throw zaf::Win32Error
        Thrown if the memory allocation fails.

    @details
        The allocated memory is zero initialized by default. Use `zaf::GlobalMemFlags::NoZeroInit`
        flag to disable zero initialization.

    @see zaf::GlobalMem::AllocMovable
    */
    static GlobalMem AllocFixed(std::size_t size, GlobalMemFlags flags = GlobalMemFlags::None);

    /**
    Creates an instance by allocating a movable memory with the specified size.

    @param size
        The size of the memory to allocate, in bytes. It can be zero.

    @param flags
        The flags that control how the memory is allocated.

    @return
        A movable memory instance. The actual size of the instance may be larger than the requested
        size.

    @post
        The returned instance is not null.

    @throw zaf::Win32Error
        Thrown if the memory allocation fails.

    @details
        The allocated memory is zero initialized by default. Use `zaf::GlobalMemFlags::NoZeroInit`
        flag to disable zero initialization.

        If the size is zero, the returned GlobalMem is a discarded instance. A discarded GlobalMem
        has zero size, cannot be locked, and should be re-allocated to a new size for further use.

    @see zaf::GlobalMem::AllocFixed
    */
    static GlobalMem AllocMovable(std::size_t size, GlobalMemFlags flags = GlobalMemFlags::None);

    /**
    Creates an instance by allocating a fixed memory and copying the specified string into
    it.

    @param string
        The string from which the content will be copied.

    @return
        A fixed memory instance that contains the specified string. The string is null-terminated.
        The memory size may be larger than the size of the string.

    @post
        The returned instance is not null.

    @throw zaf::Win32Error
        Thrown if the memory allocation fails.

    @details
        This method copies the content before the first null-terminator in the specified string to 
        the allocated memory. If there is no null-terminator found, the entire string will be 
        copied.

    @see zaf::GlobalMem::AllocFixed
    @see zaf::GlobalMem::AllocMovableFromString
    */
    static GlobalMem AllocFixedFromString(std::wstring_view string);

    /**
    Creates an instance by allocating a movable memory and copying the specified string into it.

    @param string
        The string from which the content will be copied.

    @return
        A movable memory instance that contains the specified string. The string is 
        null-terminated. The memory size may be larger than the size of the string.

    @post
        The returned instance is not null.

    @throw zaf::Win32Error
        Thrown if the memory allocation fails.

    @details
        This method copies the content before the first null-terminator in the specified string to 
        the allocated memory. If there is no null-terminator found, the entire string will be 
        copied.

    @see zaf::GlobalMem::AllocFixedFromString
    @see zaf::GlobalMem::AllocMovable
    */
    static GlobalMem AllocMovableFromString(std::wstring_view string);

public:
    /**
    Constructs a null instance.
    */
    GlobalMem() noexcept = default;

    /**
    Constructs an instance with the specified `HGLOBAL`.

    @param handle
        The `HGLOBAL` that will be managed by the instance.

    @pre 
        handle is not null.

    @throw zaf::PreconditionError

    @details
        After constructing the instance, the ownership of the `HGLOBAL` is transferred to the 
        instance, it should not be freed manually.
    */
    explicit GlobalMem(HGLOBAL handle);

    /**
    Destructs the instance by freeing the managed `HGLOBAL`.
    */
    ~GlobalMem();

    /**
    Constructs an instance by moving from another instance.

    @param other
        The other instance from which to move. It will be reset to null after moving.
    */
    GlobalMem(GlobalMem&& other) noexcept;

    /**
    Assigns the current instance by moving from another instance.

    @param other
        The other instance from which to move. It will be reset to null after moving.
    */
    GlobalMem& operator=(GlobalMem&& other) noexcept;

    /**
    Gets the size of the memory.

    @pre
        The instance is not null.

    @return
        The actual size of the memory. It may be larger than the requested allocation size. The 
        size of a discarded memory is zero.

    @throw zaf::PreconditionError

    @throw zaf::Win32Error
        Thrown if fails to get the size.
    */
    std::size_t Size() const;

    /**
    Re-allocates the memory to a new size.

    @param new_size
        The new size to re-allocate.

    @param flags
        The flags that control how the memory is re-allocated.

    @pre
        The instance is not null.

    @throw zaf::PreconditionError

    @throw zaf::Win32Error
        Thrown if fails to re-allocate.

    @details
        The original memory content will be preserved after reallocation. If the new size is 
        smaller, the content will be truncated. If the new size is larger, the additional memory 
        will be zero initialized by default. Use `zaf::GlobalMemFlags::NoZeroInit` flag to disable
        zero initialization.

        For a fixed GlobalMem, the reallocation must be in place, which means the starting address 
        of the memory will not changed. So the reallocation may fail if the starting address cannot
        be retained, regardless of whether the new size is smaller or larger than the original 
        size.
    */
    void ReAlloc(std::size_t new_size, GlobalMemFlags flags = GlobalMemFlags::None);

    /**
    Resets the managed `HGLOBAL` to a new one.

    @param new_handle
        The new `HGLOBAL` to set.

    @details
        The original `HGLOBAL` will be freed.
    */
    void Reset(HGLOBAL new_handle = nullptr) noexcept;

    /**
    Detaches the managed `HGLOBAL` and sets the current GlobalMem to null.

    @return
        The managed `HGLOBAL`. The ownership of the `HGLOBAL` is transferred to the caller, callers
        must free the `HGLOBAL` manually.
    */
    [[nodiscard]]
    HGLOBAL Detach() noexcept;

    /**
    Gets the managed `HGLOBAL`.

    @return
        The managed `HGLOBAL`.
    */
    HGLOBAL Handle() const noexcept;

    /**
    The bool conversion operator that indicates whether the instance is not null.

    @return
        True if the managed `HGLOBAL` is not null; otherwise, false.
    */
    explicit operator bool() const noexcept;
    
    /**
    Indicates whether the memory is discarded.

    @pre 
        The instance is not null.

    @return 
        True if the memory is discarded; otherwise false.

    @throw zaf::PreconditionError

    @throw zaf::Win32Error
        Thrown if fails to check.
    */
    bool IsDiscarded() const;

    /**
    Locks the memory to gain read-write access to its content.

    @pre
        The instance is not null.

    @return 
        The lock instance. Call its `Pointer()` method to obtain the pointer to the memory buffer.

    @throw zaf::PreconditionError

    @throw zaf::Win32Error
        Thrown if fails to lock. A discarded memory cannot be locked.
    */
    [[nodiscard]]
    GlobalMemLock<LPVOID> Lock();

    /**
    Locks the memory to gain read-only access to its content.

    @pre
        The instance is not null.

    @return 
        The lock instance. Call its `Pointer()` method to obtain the pointer to the memory buffer.

    @throw zaf::PreconditionError

    @throw zaf::Win32Error
        Thrown if fails to lock. A discarded memory cannot be locked.
    */
    [[nodiscard]]
    GlobalMemLock<LPCVOID> Lock() const;

    /**
    Interprets the content in the memory as a null-terminated string and converts it to a string.

    @pre
        The instance is not null.

    @return
        The string that is converted from the content in the memory.

    @throw std::bad_alloc

    @throw zaf::PreconditionError

    @throw zaf::Win32Error
        Thrown if fails to access the memory.

    @throw zaf::InvalidDataError
        Thrown if the content in the memory is not a valid null-terminated string.

    @details
        This method finds the first null-terminator in the memory and converts the content before 
        it to a string. If there is no null-terminator found, the content will be considered as an
        invalid string.
    */
    std::wstring InterpretAsString() const;

private:
    LPVOID InnerLock() const;

private:
    HGLOBAL handle_{};
};

}
