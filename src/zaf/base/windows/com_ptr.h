#pragma once

/**
@file
    Defines the `zaf::COMPtr` class template, related utility functions, and the `std::hash`
    specialization.
*/

#include <functional>
#include <type_traits>
#include <unknwn.h>
#include <zaf/base/windows/com_error.h>

namespace zaf {

/**
A smart pointer for managing the lifetime of COM pointers.

@tparam T
    The type of the COM interface that the smart pointer manages. It must be derived from 
    `IUnknown`.

@details
    `zaf::COMPtr<>` is a smart pointer that manages the lifetime of COM pointers. It automatically 
    calls `AddRef()` and `Release()` on the underlying COM pointer to ensure proper reference 
    counting.

    @note
        Difference with ATL's `CComPtr`: `zaf::COMPtr<>` takes the ownership of the COM pointer
        when constructed from a raw pointer, that is, it doesn't call `AddRef()` on the pointer,
        while `CComPtr` always calls `AddRef()` on the pointer.
*/
template<typename T>
class COMPtr {
    static_assert(std::is_base_of_v<IUnknown, T>);

public:
    /**
    Constructs a null instance.
    */
    COMPtr() noexcept : inner_(nullptr) { 

    }

    /**
    Constructs a null instance from a nullptr.
    */
    COMPtr(std::nullptr_t) noexcept : inner_(nullptr) {

    }

    /**
    Constructs an instance from the specified raw COM pointer, takes the ownership of the pointer.

    @param inner
        The raw COM pointer that the instance will own. It can be null.

    @details
        @note 
            The constructor doesn't call `AddRef()` on the pointer.

    @see zaf::MakeCOMPtr()
    @see zaf::AdoptCOMPtr()
    @see zaf::RetainCOMPtr()
    */
    explicit COMPtr(T* inner) noexcept : inner_(inner) {

    }

    /**
    Destructs the instance, releases the underlying COM pointer if it is not null.
    */
    virtual ~COMPtr() noexcept {
        Reset(nullptr);
    }

    /**
    Constructs a copy of the instance.
    */
    COMPtr(const COMPtr& other) noexcept {
        CopyFrom(other.Inner());
    }
    
    /**
    Constructs a copy of the instance from a COMPtr of a derived type.

    @tparam K
        The type of the COM interface that the other COMPtr manages. It must be derived from T.
    */
    template<typename K, std::enable_if_t<std::is_base_of_v<T, K>, int> = 0>
    COMPtr(const COMPtr<K>& other) noexcept {
        CopyFrom(other.Inner());
    }
    
    /**
    Constructs an instance by moving from another instance.
    */
    COMPtr(COMPtr&& other) noexcept : inner_(other.Detach()) {

    }

    /**
    Constructs an instance by moving from another instance of a derived type.

    @tparam K
        The type of the COM interface that the other COMPtr manages. It must be derived from T.
    */
    template<typename K, std::enable_if_t<std::is_base_of_v<T, K>, int> = 0>
    COMPtr(COMPtr<K>&& other) noexcept : inner_(other.Detach()) {

    }

    /**
    Assigns the instance from another instance, releases the underlying COM pointer.
    */
    COMPtr& operator=(const COMPtr& other) noexcept {
        if (this != &other) {
            Reset();
            CopyFrom(other.Inner());
        }
        return *this;
    }

    /**
    Assigns the instance from another instance of a derived type, releases the underlying COM 
    pointer.

    @tparam K
        The type of the COM interface that the other COMPtr manages. It must be derived from T.
    */
    template<typename K, std::enable_if_t<std::is_base_of_v<T, K>, int> = 0>
    COMPtr& operator=(const COMPtr<K>& other) noexcept {
        Reset();
        CopyFrom(other.Inner());
        return *this;
    }

    /**
    Assigns the instance by moving from another instance, releases the underlying COM pointer.
    */
    COMPtr& operator=(COMPtr&& other) noexcept {
        if (this != &other) {
            Reset();
            inner_ = other.Detach();
        }
        return *this;
    }

    /**
    Assigns the instance by moving from another instance of a derived type, releases the underlying
    COM pointer.

    @tparam K
        The type of the COM interface that the other COMPtr manages. It must be derived from T.
    */
    template<typename K, std::enable_if_t<std::is_base_of_v<T, K>, int> = 0>
    COMPtr& operator=(COMPtr<K>&& other) noexcept {
        Reset();
        inner_ = other.Detach();
        return *this;
    }

    /**
    Resets the instance to null, releases the underlying COM pointer, and returns the address of 
    the underlying COM pointer.

    @return
        The address of the underlying COM pointer.

    @details
        This method is useful when conjuncting with COM functions that return COM pointers through
        output parameters, avoiding the risk of memory leaks caused by overwriting the existing 
        COM pointer without releasing it first.
        
        Example:
        @code{.cpp}
        zaf::COMPtr<IDataObject> ptr;  // ptr may have pointed to a COM object before.
        OleGetClipboard(ptr.Reset());
        @endcode

    @see zaf::COMPtr::ResetAsVoid()
    */
    T** Reset() noexcept {
        Reset(nullptr);
        return &inner_;
    }

    /**
    Resets the instance to null, releases the underlying COM pointer, and returns the address of
    the underlying COM pointer as a void pointer.

    @return
        The address of the underlying COM pointer as a void pointer.

    @details
        This method is similar to `zaf::COMPtr::Reset()`, but returns the address of the
        underlying COM pointer as a void pointer. It is useful when conjuncting with COM functions 
        that return COM pointers through output parameters that defined as `LPVOID*`.

        Example:
        @code{.cpp}
        COMPtr<IXmlReader> ptr;  // ptr may have pointed to a COM object before.
        CreateXmlReader(__uuidof(IXmlReader), ptr.ResetAsVoid(), nullptr);
        @endcode
       
    @see zaf::COMPtr::Reset()
    */
    void** ResetAsVoid() noexcept {
        return reinterpret_cast<void**>(Reset());
    }

    /**
    Resets the instance to manage the specified COM pointer, releases the underlying COM pointer.

    @param new_inner
        The new COM pointer that the instance will manage. It can be null.
    */
    void Reset(T* new_inner) noexcept {
        if (inner_ != new_inner) {
            if (inner_) {
                inner_->Release();
            }
            inner_ = new_inner;
        }
    }

    /**
    Detaches the underlying COM pointer from the instance, returns the pointer without changing its
    reference count.

    @return
        The underlying COM pointer that the instance manages.

    @details
        After calling this method, the instance will become null and no longer manage the COM 
        pointer.

    @see zaf::COMPtr::Inner()
    */
    T* Detach() noexcept {
        auto result = inner_;
        inner_ = nullptr;
        return result;
    }

    /**
    Gets the underlying COM pointer that the instance manages without changing its reference count.

    @return
        The underlying COM pointer that the instance manages.

    @see zaf::COMPtr::Detach()
    */
    T* Inner() const noexcept {
        return inner_;
    }

    /**
    Tries to query the underlying COM pointer for the specified interface and returns a new COMPtr
    that manages the queried interface pointer.

    @tparam I
        The type of the COM interface to query for. It must be derived from `IUnknown`. The 
        interface ID is obtained from the type using `__uuidof(I)`.

    @return
        A new COMPtr that manages the queried interface pointer. It is null if the query fails.
    */
    template<typename I>
    COMPtr<I> TryQuery() const noexcept {
        return TryQuery<I>(__uuidof(I));
    }

    /**
    Tries to query the underlying COM pointer for the specified interface and returns a new COMPtr
    that manages the queried interface pointer.

    @tparam I
        The type of the COM interface to query for. It must be derived from `IUnknown`.

    @param iid
        The interface ID of the COM interface to query for.

    @return
        A new COMPtr that manages the queried interface pointer. It is null if the query fails.
    */
    template<typename I>
    COMPtr<I> TryQuery(const IID& iid) const noexcept {
        auto [hresult, ptr] = InnerQuery<I>(iid);
        if (FAILED(hresult)) {
            return nullptr;
        }
        return ptr;
    }

    /**
    Queries the underlying COM pointer for the specified interface and returns a new COMPtr that
    manages the queried interface pointer.

    @tparam I
        The type of the COM interface to query for. It must be derived from `IUnknown`. The
        interface ID is obtained from the type using `__uuidof(I)`.

    @return
        A new COMPtr that manages the queried interface pointer.

    @throw zaf::COMError
        Thrown if the query fails.
    */
    template<typename I>
    COMPtr<I> Query() const {
        return Query<I>(__uuidof(I));
    }

    /**
    Queries the underlying COM pointer for the specified interface and returns a new COMPtr that
    manages the queried interface pointer.

    @tparam I
        The type of the COM interface to query for. It must be derived from `IUnknown`.

    @param iid
        The interface ID of the COM interface to query for.

    @return
        A new COMPtr that manages the queried interface pointer.

    @throw zaf::COMError
        Thrown if the query fails.
    */
    template<typename I>
    COMPtr<I> Query(const IID& iid) const {
        auto [hresult, ptr] = InnerQuery<I>(iid);
        ZAF_THROW_IF_COM_ERROR(hresult);
        return ptr;
    }

    /**
    Checks whether the instance has a not null underlying COM pointer.
    */
    explicit operator bool() const noexcept {
        return IsValid();
    }

    /**
    Enables calling methods of the underlying COM pointer directly through the instance.
    */
    T* operator->() const noexcept {
        return inner_;
    }

    /**
    Compares the underyling COM pointers of two instances of COMPtr.
    */
    friend auto operator<=>(const COMPtr&, const COMPtr&) noexcept = default;

private:
    bool IsValid() const noexcept {
        return !!inner_;
    }

    void CopyFrom(T* inner) {
        inner_ = inner;
        if (inner_) {
            inner_->AddRef();
        }
    }

    template<typename I>
    std::pair<HRESULT, COMPtr<I>> InnerQuery(const IID& iid) const noexcept {
        COMPtr<I> result;
        HRESULT hresult = inner_->QueryInterface(iid, result.ResetAsVoid());
        return { hresult, std::move(result) };
    }

private:
    T* inner_;
};


/**
Creates a new COM object of the specified class and returns a COMPtr that manages the object.

@tparam CLASS
    The class of the COM object to create. It must be derived from `IUnknown`.

@tparam ARGUMENT_TYPES
    The types of the arguments to pass to the constructor of the COM object.

@param arguments
    The arguments to pass to the constructor of the COM object.

@return
    A COMPtr that manages the newly created COM object.

@throw std::bad_alloc

@throw ...
    Any exception thrown by the constructor of the COM object.

@details
    This function uses the `new` operator to create the COM object.

@relatesalso zaf::COMPtr
*/
template<typename CLASS, typename... ARGUMENT_TYPES>
COMPtr<CLASS> MakeCOMPtr(ARGUMENT_TYPES&&... arguments) {
    return COMPtr<CLASS>{ new CLASS(std::forward<ARGUMENT_TYPES>(arguments)...) };
}


/**
Adopts the specified raw COM pointer into a COMPtr without calling AddRef() on the pointer.

@tparam T
    The type of the COM interface that the COMPtr will manage. It must be derived from `IUnknown`.

@param ptr
    The raw COM pointer to adopt. It can be null.

@return
    A COMPtr that manages the specified COM pointer. It is null if `ptr` is null.

@details
    This utility function is equivalent to constructing a COMPtr with the raw pointer, but
    eliminates the need to explicitly specify the type of the COMPtr.

@see zaf::RetainCOMPtr()

@relatesalso zaf::COMPtr
*/
template<typename T>
COMPtr<T> AdoptCOMPtr(T* ptr) noexcept {
    return COMPtr<T>{ ptr };
}


/**
Retains the specified raw COM pointer in a COMPtr by calling AddRef() on the pointer.

@tparam T
    The type of the COM interface that the COMPtr will manage. It must be derived from `IUnknown`.

@param ptr
    The raw COM pointer to retain. It can be null.

@return
    A COMPtr that manages the specified COM pointer. It is null if `ptr` is null.

@details
    This function is useful when the raw COM pointer is already being managed elsewhere and it 
    needs to be passed to a function that takes a COMPtr, for example, in a callback function of 
    a COM interface.
    
@see zaf::AdoptCOMPtr()

@relatesalso zaf::COMPtr
*/
template<typename T>
COMPtr<T> RetainCOMPtr(T* ptr) noexcept {
    if (ptr) {
        ptr->AddRef();
    }
    return COMPtr<T>{ ptr };
}

}  // zaf


namespace std {

/**
The `std::hash` specialization for `zaf::COMPtr`.

@tparam T
    The type of the COM interface that the `zaf::COMPtr` manages.

@details
    The hash value is calculated from the underlying COM pointer.
*/
template<typename T>
struct hash<zaf::COMPtr<T>> {
    std::size_t operator()(const zaf::COMPtr<T>& ptr) const noexcept {
        return std::hash<T*>()(ptr.Inner());
    }
};

}