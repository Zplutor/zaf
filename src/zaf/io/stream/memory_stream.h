#pragma once

/**
@file
    Defines the `zaf::MemoryStream` wrapper class.
*/

#include <span>
#include <zaf/io/stream/i_memory_stream.h>
#include <zaf/io/stream/stream.h>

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
        The new memory stream. The content of the stream is zero-initialized.

    @post
        The returned stream is not null.

    @throw std::bad_alloc
        Thrown if memory allocation fails.
    */
    static MemoryStream FromMemory(std::size_t initial_size);

    /**
    Creates a memory stream whose data is copied from the specified memory.

    @param data
        The pointer to the memory.

    @param size
        The size of the memory.

    @pre
        data is not null.

    @return
        The new memory stream.

    @post
        The returned stream is not null.

    @throw zaf::PreconditionError
        Thrown if the precondition is violated.

    @throw std::bad_alloc
        Thrown if memory allocation fails.
    */
    static MemoryStream FromMemory(const void* data, std::size_t size);

    /**
    Creates a read-only stream on the specified memory.

    @param data
        The pointer to the memory. The memory won't be copied into the stream, users should ensure
        that the memory is valid during the lifecycle of the stream.

    @param size
        The size of the memory.

    @pre
        data is not null.

    @return
        The stream that reads directly from the specified memory.

    @post
        The returned stream is not null.

    @throw zaf::PreconditionError
        Thrown if the precondition is violated.

    @throw std::bad_alloc
        Thrown if fails to create the stream.
    */
    static MemoryStream CreateOnMemory(const void* data, std::size_t size);

    /**
    Creates a read-write stream on the specified memory.

    @param data
        The pointer to the memory. The memory won't be copied into the stream, users should ensure
        that the memory is valid during the lifecycle of the stream.

    @param size
        The size of the memory.

    @pre
        data is not null.

    @return
        The stream that reads from and writes to the specified memory directly. The length of the
        stream is fixed.

    @post
        The returned stream is not null.

    @throw zaf::PreconditionError
        Thrown if the precondition is violated.

    @throw std::bad_alloc
        Thrown if fails to create the stream.
    */
    static MemoryStream CreateOnMemory(void* data, std::size_t size);

    /**
    Creates a read-only stream on the specified GlobalMem object.

    @param global_mem
        The GlobalMem object on which the stream created. The content of the object won't be copied
        into the stream, users should ensure that the object is valid during the lifecycle of the
        stream.

    @pre
        global_mem is not null.

    @return
        The stream that reads directly from the specified GlobalMem object.

    @post
        The returned stream is not null.

    @throw zaf::PreconditionError
        Thrown if the precondition is violated.

    @throw std::bad_alloc
        Thrown if fails to create the stream.
    */
    static MemoryStream CreateOnGlobalMem(const GlobalMem& global_mem);

    /**
    Creates a read-write stream on the specified GlobalMem object.

    @param global_mem
        The GlobalMem object on which the stream created. The content of the object won't be copied
        into the stream, users should ensure that the object is valid during the lifecycle of the
        stream.

    @pre
        global_mem is not null.

    @return
        The stream that reads from and writes to the specified GlobalMem object directly.

    @post
        The returned stream is not null.

    @throw zaf::PreconditionError
        Thrown if the precondition is violated.

    @throw std::bad_alloc
        Thrown if fails to create the stream.
    */
    static MemoryStream CreateOnGlobalMem(GlobalMem& global_mem);

    /**
    Creates an instance with the specified COM pointer.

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
        A span over the buffer. The span is empty if the stream has no buffer.

    @throw zaf::COMError
        Thrown if the operation fails.
    */
    std::span<const std::byte> GetBuffer() const;

protected:
    explicit MemoryStream(COMPtr<IMemoryStream> ptr) noexcept;

private:
    COMPtr<IMemoryStream> ptr_;
};

}