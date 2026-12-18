#pragma once

/**
@file
    Defines the `zaf::MemoryStream` wrapper class.
*/

#include <zaf/base/windows/com/stream/i_memory_stream.h>
#include <zaf/base/windows/com/stream/stream.h>

namespace zaf {

/**
A wrapper class over the `zaf::IMemoryStream` interface.
*/
class MemoryStream : public Stream {
public:
    /**
    Creates a memory stream with the specified initial size.

    @param initial_size
        The initial size of the stream.

    @return
        A new memory stream. The content of the stream is zero-initialized. The size of the stream
        will auto grow up if needed.

    @throw std::bad_alloc
    */
    static MemoryStream Create(std::size_t initial_size = 0);

    /**
    Creates a memory stream by copying the specified memory.

    @param data
        The pointer to the memory.

    @param size
        The size of the memory.

    @param access_mode
        The access mode of the stream.

    @pre
        data is not null.

    @return
        A new memory stream whose data is copied from the specified memory. If the stream is
        writable, its size will auto grow up if needed.

    @throw std::bad_alloc
    @throw zaf::PreconditionError
    */
    static MemoryStream CreateFromMemory(
        const void* data,
        std::size_t size,
        StreamAccessMode access_mode = StreamAccessMode::ReadWrite);

    /**
    Creates a read-only memory stream over the specified memory without copying it.

    @param data
        The pointer to the memory. The memory should be valid during the lifetime of the stream.

    @param size
        The size of the memory.

    @pre
        data is not null.

    @return
        A read-only memory stream that reads directly from the specified memory.

    @throw std::bad_alloc
    @throw zaf::PreconditionError
    */
    static MemoryStream CreateOverMemory(const void* data, std::size_t size);

    /**
    Creates a memory stream over the specified memory without copying it.

    @param data
        The pointer to the memory. The memory should be valid during the lifetime of the stream.

    @param size
        The size of the memory.

    @param access_mode
        The access mode of the stream.

    @pre
        data is not null.

    @return
        A memory stream that reads from and writes to the specified memory directly. The 
        length of the stream is fixed.

    @throw std::bad_alloc
    @throw zaf::PreconditionError
    */
    static MemoryStream CreateOverMemory(
        void* data, 
        std::size_t size,
        StreamAccessMode access_mode = StreamAccessMode::ReadWrite);

    /**
    Creates a memory stream by adopting the specified global memory object as its backing storage.

    @param global_mem
        The GlobalMem object that the stream adopts. It will be freed when the stream is destroyed.

    @param access_mode
        The access mode of the stream.

    @pre
        The managed `HGLOBAL` of the specified GlobalMem object is not null.

    @return
        A new memory stream that uses the specified GlobalMem object as the backing storage. If the
        stream is writable, its size will auto grow up if needed.

    @throw std::bad_alloc
    @throw zaf::PreconditionError
    */
    static MemoryStream CreateFromGlobalMem(
        GlobalMem&& global_mem,
        StreamAccessMode access_mode = StreamAccessMode::ReadWrite);

    /**
    Creates a read-only memory stream over the specified GlobalMem object without adopting it.

    @param global_mem
        The GlobalMem object over which the stream created. It should be valid during the lifetime
        of the stream.

    @pre
        The managed `HGLOBAL` of the specified GlobalMem object is not null.

    @return
        A read-only stream that reads directly from the specified GlobalMem object.

    @throw std::bad_alloc
    @throw zaf::PreconditionError
    */
    static MemoryStream CreateOverGlobalMem(const GlobalMem& global_mem);

    /**
    Creates a memory stream over the specified GlobalMem object without copying it.

    @param global_mem
        The GlobalMem object over which the stream created. It should be valid during the lifetime
        of the stream.

    @param access_mode
        The access mode of the stream.

    @pre
        The managed `HGLOBAL` of the specified GlobalMem object is not null.

    @return
        A memory stream that reads from and writes to the specified GlobalMem object directly.

    @throw std::bad_alloc
    @throw zaf::PreconditionError
    */
    static MemoryStream CreateOverGlobalMem(
        GlobalMem& global_mem, 
        StreamAccessMode access_mode = StreamAccessMode::ReadWrite);

    /**
    Creates an instance from the specified COM pointer.

    @param ptr
        The COM pointer that the instance owns.

    @pre
        ptr is not null.

    @throw zaf::PreconditionError
    */
    static MemoryStream FromPtr(COMPtr<IMemoryStream> ptr);

public:
    /**
    Gets the underlying COM pointer.

    @return
        The COM pointer that the instance owns.
    */
    const COMPtr<IMemoryStream>& Ptr() const noexcept;

    /**
    Gets the buffer of the memory stream.

    @return
        The pointer to the buffer. It may be null at some cases, such as the stream is empty.

    @throw zaf::COMError
        Thrown if the operation fails.
    */
    const std::byte* GetBuffer() const;

protected:
    explicit MemoryStream(COMPtr<IMemoryStream> ptr) noexcept;

private:
    COMPtr<IMemoryStream> ptr_;
};

}