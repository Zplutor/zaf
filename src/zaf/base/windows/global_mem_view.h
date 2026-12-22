#pragma once

/**
@file
    Defines the `zaf::GlobalMemView` class.
*/

#include <zaf/base/non_copyable.h>
#include <zaf/base/windows/global_mem.h>

namespace zaf {

/**
Represents a non-owning view of a `HGLOBAL`, providing consistent access methods as 
`zaf::GlobalMem`.

@details
    Users can use operator `*` and operator `->` to obtain a `zaf::GlobalMem` instance, and use it
    to access the `HGLOBAL`. Note that the `zaf::GlobalMem` instance obtained this way does not own
    the `HGLOBAL`, and it won't free the `HGLOBAL` when destructed.
*/
class GlobalMemView : NonCopyable {
public:
    /**
    Constructs a null instance.
    */
    GlobalMemView() noexcept;

    /**
    Constructs an instance with the specified `HGLOBAL`.

    @param handle
        The `HGLOBAL` that will be viewed by the instance. Its ownership will not be transferred to
        the instance, it should outlive the instance.

    @pre
        handle is not null.

    @throw zaf::PreconditionError
    */
    explicit GlobalMemView(HGLOBAL handle);

    /**
    Destructs the instance without freeing the `HGLOBAL`.
    */
    ~GlobalMemView();

    /**
    Constructs an instance by moving from another instance.
    */
    GlobalMemView(GlobalMemView&& other) noexcept;

    /**
    Assigns the current instance by moving from another instance.

    @param other
        The other instance from which to move. It will be reset to null after moving.

    @return
        The current instance.
    */
    GlobalMemView& operator=(GlobalMemView&& other) noexcept;

    /**
    Indicates whether the instance is not null.

    @return
        True if the instance is not null, false otherwise.
    */
    explicit operator bool() const noexcept;
    
    /**
    Gets a reference to a `zaf::GlobalMem` that accesses the `HGLOBAL`.

    @return
        A reference to a `zaf::GlobalMem`.
    */
    const GlobalMem& operator*() const noexcept;

    /**
    Gets a pointer to a `zaf::GlobalMem` that accesses the `HGLOBAL`.

    @return
        A pointer to a `zaf::GlobalMem`.
    */
    const GlobalMem* operator->() const noexcept;

private:
    void Discard();

private:
    GlobalMem global_mem_;
};

}
