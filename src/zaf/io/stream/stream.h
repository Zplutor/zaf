#pragma once

/**
@file
    Defines the `zaf::Stream` wrapper class and related facilities.
*/

#include <Objidl.h>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <zaf/base/windows/com/com_ptr.h>

namespace zaf {

class GlobalMem;

/**
The access mode of a stream.
*/
enum class StreamAccessMode {

    /**
    The stream is read-only.
    */
    Read = STGM_READ,

    /**
    The stream is write-only.
    */
    Write = STGM_WRITE,

    /**
    The stream is readable and writable.
    */
    ReadWrite = STGM_READWRITE,
};


/**
The origin from which the offset is applied when seeking within a stream.
*/
enum class StreamSeekOrigin {

    /**
    Seeks relative to the beginning of the stream.
    */
    Begin = STREAM_SEEK_SET,

    /**
    Seeks relative to the current position in the stream.
    */
    Current = STREAM_SEEK_CUR,

    /**
    Seeks relative to the end of the stream.
    */
    End = STREAM_SEEK_END,
};


/**
A wrapper class over the `IStream` interface.
*/
class Stream {
public:
    /**
    Creates a stream from the specified file.

    @param path
        The file path from which the stream is created.

    @param access_mode
        The access mode of the stream.

    @return
        A new stream that uses the specified file as its backing storage.

    @throw zaf::COMError
        Thrown if fail to create the stream.
    */
    static Stream CreateFromFile(
        const std::filesystem::path& path,
        StreamAccessMode access_mode = StreamAccessMode::Read);

    /**
    Creates an instance from the specified COM pointer.

    @param ptr
        The COM pointer that the instance owns.

    @pre
        ptr is not null.

    @throw zaf::PreconditionError
    */
    static Stream FromPtr(COMPtr<IStream> ptr);

public:
    /**
    Gets the underlying COM pointer.

    @return
        The COM pointer that the instance owns.
    */
    const COMPtr<IStream>& Ptr() const noexcept;

    /**
    Gets the access mode of the stream.

    @return
        The access mode of the stream.

    @throw zaf::COMError
        Thrown if the operation fails.
    */
    StreamAccessMode AccessMode() const;

    /**
    Indicates whether the stream is readable.

    @return
        True if the stream is readable; otherwise false.

    @throw zaf::COMError
        Thrown if the operation fails.

    @details
        This method is equivalent to checking whether the access mode of the stream is `Read` or 
        `ReadWrite`.
    */
    bool CanRead() const;

    /**
    Indicates whether the stream is writable.

    @return
        True if the stream is writable; otherwise false.

    @throw zaf::COMError
        Thrown if the operation fails.

    @details
        This methods is equivalent to checking whether the access mode of the stream is `Write` or
        `ReadWrite`.
    */
    bool CanWrite() const;

    /**
    Gets the size of the stream.

    @return
        The size of the stream.

    @throw zaf::COMError
        Thrown if the operation fails.
    */
    std::uint64_t Size() const;

    /**
    Gets the current read write position of the stream.

    @return
        The current read write position of the stream.

    @throw zaf::COMError
        Thrown if the operation fails.
    */
    std::uint64_t Position() const;

    /**
    Changes the read write position of the stream.

    @param origin
        The origin from which the offset is applied.
 
    @param offset
        The offset, in bytes, to move the position of the stream. A positive value moves the 
        position forward, while a negative value moves it backward.
 
    @return
        The new position of the stream, measured in bytes from the beginning.

    @throw zaf::COMError
        Thrown if fails to change the position.
    */
    std::uint64_t Seek(StreamSeekOrigin origin, std::int64_t offset);

    /**
    Reads content at the current position from the stream.

    @param size
        The content size to read, in bytes.

    @param data
        A pointer to the buffer that will receive the read content.

    @pre
        data is not null.

    @return
        The size of the content that is written to the buffer, in bytes.

    @throw zaf::COMError
        Thrown if the operation fails.
    */
    std::size_t Read(std::size_t size, void* data) const;

    /**
    Writes content to the stream at the current position.

    @param data
        A pointer to the buffer from which the content will be read.

    @param size
        The size of the content what will be written, in bytes.

    @pre 
        data is not null.

    @return
        The size of the content that is written to the stream, in bytes.

    @throw zaf::COMError
        Thrown if the operation fails.
    */
    std::size_t Write(const void* data, std::size_t size);

    /**
    Creates a new stream that provides a view of the same underlying storage as the current stream.

    @return
        A view stream that shares the underlying storage with the current stream but has its own
        seek position.

    @throw zaf::COMError
        Thrown if the operation fails.

    @details
        This method calls `IStream::Clone()` to create the new stream.
    */
    Stream CloneAsView() const;

protected:
    explicit Stream(COMPtr<IStream> ptr) noexcept;

private:
    COMPtr<IStream> ptr_;
};

}