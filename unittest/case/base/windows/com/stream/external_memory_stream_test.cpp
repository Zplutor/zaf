#include <gtest/gtest.h>
#include <array>
#include <string>
#include <string_view>
#include <zaf/base/error/precondition_error.h>
#include <zaf/base/windows/com/com_error.h>
#include <zaf/base/windows/com/stream/memory_stream.h>

using namespace zaf;

namespace {

MemoryStream AsMemoryStream(const Stream& stream) {
    return MemoryStream::FromPtr(stream.Ptr().Query<IMemoryStream>(IID_IMemoryStream));
}

}

TEST(ExternalMemoryStreamTest, CreateOverMemory_Const_Precondition) {
    const void* memory{};
    ASSERT_THROW(MemoryStream::CreateOverMemory(memory, 1), PreconditionError);
}


TEST(ExternalMemoryStreamTest, CreateOverMemory_Const_ZeroSize) {

    auto source = "content";
    auto stream = MemoryStream::CreateOverMemory(source, 0);
    ASSERT_EQ(stream.Size(), 0);
    ASSERT_EQ(stream.Position(), 0);
    //The underlying buffer points to the original content even if the size is zero.
    ASSERT_EQ(reinterpret_cast<const char*>(stream.GetBuffer()), source);

    ASSERT_FALSE(stream.CanWrite());
    ASSERT_THROW(stream.Write("1", 1), COMError);

    ASSERT_TRUE(stream.CanRead());
    std::array<std::byte, 2> buffer{};
    auto read_size = stream.Read(2, &buffer[0]);
    ASSERT_EQ(read_size, 0);
    ASSERT_EQ(buffer[0], std::byte{});
    ASSERT_EQ(buffer[1], std::byte{});
}


TEST(ExternalMemoryStreamTest, CreateOverMemory_Const_NoneZeroSize) {

    const std::byte* content = reinterpret_cast<const std::byte*>("01234");

    auto stream = MemoryStream::CreateOverMemory(content, 3);
    ASSERT_EQ(stream.Size(), 3);
    ASSERT_EQ(stream.Position(), 0);
    ASSERT_EQ(stream.GetBuffer(), content);

    ASSERT_FALSE(stream.CanWrite());
    ASSERT_THROW(stream.Write("1234", 4), COMError);

    ASSERT_TRUE(stream.CanRead());
    std::array<char, 5> buffer{};
    auto read_size = stream.Read(5, &buffer[0]);
    ASSERT_EQ(read_size, 3);
    ASSERT_EQ(buffer[0], '0');
    ASSERT_EQ(buffer[1], '1');
    ASSERT_EQ(buffer[2], '2');
    ASSERT_EQ(buffer[3], 0);
    ASSERT_EQ(buffer[4], 0);
}


TEST(ExternalMemoryStreamTest, CreateOverMemory_Mutable_Precondition) {
    void* memory{};
    ASSERT_THROW(MemoryStream::CreateOverMemory(memory, 1), PreconditionError);
}


TEST(ExternalMemoryStreamTest, CreateOverMemory_Mutable_ZeroSize) {

    std::string source = "content";
    auto stream = MemoryStream::CreateOverMemory(source.data(), 0);
    ASSERT_EQ(stream.Size(), 0);
    ASSERT_EQ(stream.Position(), 0);
    //The underlying buffer points to the original content even if the size is zero.
    ASSERT_EQ(reinterpret_cast<const char*>(stream.GetBuffer()), source.data());

    ASSERT_TRUE(stream.CanWrite());
    ASSERT_THROW(stream.Write("1", 1), COMError);

    ASSERT_TRUE(stream.CanRead());
    std::array<std::byte, 2> buffer{};
    auto read_size = stream.Read(2, &buffer[0]);
    ASSERT_EQ(read_size, 0);
    ASSERT_EQ(buffer[0], std::byte{});
    ASSERT_EQ(buffer[1], std::byte{});
}


TEST(ExternalMemoryStreamTest, CreateOverMemory_Mutable_NoneZeroSize) {

    std::string source = "01234";
    auto* content = reinterpret_cast<std::byte*>(source.data());

    auto stream = MemoryStream::CreateOverMemory(content, 3);
    ASSERT_EQ(stream.Size(), 3);
    ASSERT_EQ(stream.Position(), 0);
    ASSERT_EQ(stream.GetBuffer(), content);

    ASSERT_TRUE(stream.CanWrite());
    ASSERT_EQ(stream.Write("1234", 4), 3);
    ASSERT_EQ(source[0], '1');
    ASSERT_EQ(source[1], '2');
    ASSERT_EQ(source[2], '3');
    ASSERT_EQ(source[3], '3');
    ASSERT_EQ(source[4], '4');

    ASSERT_TRUE(stream.CanRead());
    stream.Seek(StreamSeekOrigin::Begin, 0);
    std::array<char, 5> buffer{};
    auto read_size = stream.Read(5, &buffer[0]);
    ASSERT_EQ(read_size, 3);
    ASSERT_EQ(buffer[0], '1');
    ASSERT_EQ(buffer[1], '2');
    ASSERT_EQ(buffer[2], '3');
    ASSERT_EQ(buffer[3], 0);
    ASSERT_EQ(buffer[4], 0);
}


TEST(ExternalMemoryStreamTest, CreateOverMemory_Mutable_ReadOnly) {

    std::string memory = "Read";
    auto stream = MemoryStream::CreateOverMemory(
        memory.data(),
        memory.size(),
        StreamAccessMode::Read);

    ASSERT_TRUE(stream.CanRead());
    char buffer[4]{};
    auto read_size = stream.Read(4, buffer);
    ASSERT_EQ(read_size, 4);
    ASSERT_EQ(buffer[0], 'R');
    ASSERT_EQ(buffer[1], 'e');
    ASSERT_EQ(buffer[2], 'a');
    ASSERT_EQ(buffer[3], 'd');

    ASSERT_FALSE(stream.CanWrite());
    ASSERT_THROW(stream.Write("1234", 4), COMError);
}


TEST(ExternalMemoryStreamTest, CreateOverMemory_Mutable_WriteOnly) {

    std::string memory = "Write";
    auto stream = MemoryStream::CreateOverMemory(
        memory.data(),
        memory.size(),
        StreamAccessMode::Write);

    ASSERT_FALSE(stream.CanRead());
    std::byte byte{};
    ASSERT_THROW(stream.Read(1, &byte), COMError);

    ASSERT_TRUE(stream.CanWrite());
    stream.Write("1234", 4);
    ASSERT_EQ(memory[0], '1');
    ASSERT_EQ(memory[1], '2');
    ASSERT_EQ(memory[2], '3');
    ASSERT_EQ(memory[3], '4');
    ASSERT_EQ(memory[4], 'e');
}


TEST(ExternalMemoryStreamTest, CreateOverMemory_Mutable_ReadWrite) {

    std::array<char, 10> memory{};
    auto stream = MemoryStream::CreateOverMemory(memory.data(), memory.size());

    ASSERT_TRUE(stream.CanRead());
    ASSERT_TRUE(stream.CanWrite());
    stream.Write("from", 4);

    stream.Seek(StreamSeekOrigin::Begin, 0);
    std::array<char, 4> read_content;
    stream.Read(4, &read_content[0]);
    ASSERT_EQ(read_content[0], 'f');
    ASSERT_EQ(read_content[1], 'r');
    ASSERT_EQ(read_content[2], 'o');
    ASSERT_EQ(read_content[3], 'm');

    std::string writable{ "WriteToMutableMemory" };
    stream = MemoryStream::CreateOverMemory(writable.data(), writable.size());

    ASSERT_EQ(stream.Write("WRITE", 5), 5);
    ASSERT_EQ(stream.Position(), 5);
    ASSERT_EQ(writable, "WRITEToMutableMemory");

    //Write content that beyond the length of the memory.
    std::string_view extra = "TOMUTABLEMEMORY-!!";
    ASSERT_EQ(stream.Write(extra.data(), extra.size()), 15);
    ASSERT_EQ(stream.Position(), 20);
    ASSERT_EQ(stream.Size(), 20);
    ASSERT_EQ(writable, "WRITETOMUTABLEMEMORY");

    //Write more content to the end of the stream.
    ASSERT_EQ(stream.Write("0", 0), 0);
    ASSERT_THROW(stream.Write("1", 1), COMError);
    ASSERT_EQ(stream.Position(), 20);
    ASSERT_EQ(stream.Size(), 20);
    ASSERT_EQ(writable, "WRITETOMUTABLEMEMORY");
}


TEST(ExternalMemoryStreamTest, GetPosition) {

    std::string memory("StreamTest.GetPosition");
    auto stream = MemoryStream::CreateOverMemory(memory.data(), memory.size());
    ASSERT_EQ(stream.Position(), 0);

    auto buffer = std::make_unique<std::byte[]>(1);
    stream.Read(1, buffer.get());
    ASSERT_EQ(stream.Position(), 1);

    buffer = std::make_unique<std::byte[]>(3);
    stream.Read(3, buffer.get());
    ASSERT_EQ(stream.Position(), 4);

    stream.Seek(StreamSeekOrigin::Begin, 2);
    ASSERT_EQ(stream.Position(), 2);

    stream.Seek(StreamSeekOrigin::Current, 3);
    ASSERT_EQ(stream.Position(), 5);

    stream.Seek(StreamSeekOrigin::End, 0);
    ASSERT_EQ(stream.Position(), 22);
}


TEST(ExternalMemoryStreamTest, Read) {

    std::string memory{ "FromMemoryNotOwnFunction" };

    auto stream = MemoryStream::CreateOverMemory(memory.data(), memory.size());

    //Test get length
    ASSERT_EQ(stream.Size(), memory.length());

    char buffer[10]{};
    auto read_size = stream.Read(10, buffer);
    ASSERT_EQ(read_size, 10);
    ASSERT_EQ(std::memcmp(buffer, "FromMemory", read_size), 0);

    read_size = stream.Read(6, buffer);
    ASSERT_EQ(read_size, 6);
    ASSERT_EQ(std::memcmp(buffer, "NotOwn", read_size), 0);

    read_size = stream.Read(100, buffer);
    ASSERT_EQ(read_size, 8);
    ASSERT_EQ(std::memcmp(buffer, "Function", read_size), 0);

    read_size = stream.Read(10, buffer);
    ASSERT_EQ(read_size, 0);
}


TEST(ExternalMemoryStreamTest, Seek) {

    std::string memory{ "FromMemoryNotOwn_Seek" };
    auto stream = MemoryStream::CreateOverMemory(memory.data(), memory.size());

    auto new_seek = stream.Seek(StreamSeekOrigin::Begin, 5);
    ASSERT_EQ(new_seek, 5);
    char buffer[10]{};
    auto read_size = stream.Read(4, buffer);
    ASSERT_EQ(read_size, 4);
    ASSERT_EQ(std::memcmp(buffer, "emor", read_size), 0);

    new_seek = stream.Seek(StreamSeekOrigin::Current, -3);
    ASSERT_EQ(new_seek, 6);
    read_size = stream.Read(4, buffer);
    ASSERT_EQ(read_size, 4);
    ASSERT_EQ(std::memcmp(buffer, "mory", read_size), 0);

    new_seek = stream.Seek(StreamSeekOrigin::End, -9);
    ASSERT_EQ(new_seek, 12);
    read_size = stream.Read(4, buffer);
    ASSERT_EQ(read_size, 4);
    ASSERT_EQ(std::memcmp(buffer, "tOwn", read_size), 0);

    //Seek to end
    new_seek = stream.Seek(StreamSeekOrigin::Begin, 100);
    ASSERT_EQ(new_seek, memory.length());

    new_seek = stream.Seek(StreamSeekOrigin::Current, 100);
    ASSERT_EQ(new_seek, memory.length());

    new_seek = stream.Seek(StreamSeekOrigin::End, 100);
    ASSERT_EQ(new_seek, memory.length());

    //Exception
    ASSERT_THROW(stream.Seek(StreamSeekOrigin::Begin, -30), COMError);
    ASSERT_THROW(stream.Seek(StreamSeekOrigin::Current, -30), COMError);
    ASSERT_THROW(stream.Seek(StreamSeekOrigin::End, -30), COMError);
}


TEST(ExternalMemoryStreamTest, CloneAsView_BasicInfo) {

    auto original_stream = MemoryStream::CreateOverMemory("AAAA", 4);

    auto view_stream1 = AsMemoryStream(original_stream.CloneAsView());
    ASSERT_EQ(original_stream.GetBuffer(), view_stream1.GetBuffer());
    ASSERT_EQ(original_stream.Size(), view_stream1.Size());
    ASSERT_EQ(original_stream.AccessMode(), view_stream1.AccessMode());

    auto view_stream2 = AsMemoryStream(view_stream1.CloneAsView());
    ASSERT_EQ(original_stream.GetBuffer(), view_stream2.GetBuffer());
    ASSERT_EQ(original_stream.Size(), view_stream2.Size());
    ASSERT_EQ(original_stream.AccessMode(), view_stream2.AccessMode());
}


TEST(ExternalMemoryStreamTest, CloneAsView_SeekPosition) {

    std::string memory("AAAA");
    auto original_stream = MemoryStream::CreateOverMemory(memory.data(), memory.size());
    original_stream.Seek(StreamSeekOrigin::Begin, 2);

    auto view_stream1 = AsMemoryStream(original_stream.CloneAsView());
    ASSERT_EQ(original_stream.Position(), view_stream1.Position());

    // Seek the view stream, the original stream will not change.
    view_stream1.Seek(StreamSeekOrigin::Begin, 3);
    ASSERT_EQ(original_stream.Position(), 2);
    ASSERT_EQ(view_stream1.Position(), 3);

    auto view_stream2 = AsMemoryStream(view_stream1.CloneAsView());
    ASSERT_EQ(view_stream1.Position(), view_stream2.Position());
}


TEST(ExternalMemoryStreamTest, CloneAsView_WriteToSameBuffer) {

    // The underlying memory cannot grow, so it is sized for the writes below.
    std::string memory("AAAAA");
    auto original_stream = MemoryStream::CreateOverMemory(memory.data(), memory.size());

    auto view_stream1 = AsMemoryStream(original_stream.CloneAsView());
    view_stream1.Write("BBB", 3);
    {
        std::array<char, 4> buffer{};
        original_stream.Read(4, &buffer[0]);
        ASSERT_EQ(buffer[0], 'B');
        ASSERT_EQ(buffer[1], 'B');
        ASSERT_EQ(buffer[2], 'B');
        ASSERT_EQ(buffer[3], 'A');
    }

    auto view_stream2 = AsMemoryStream(view_stream1.CloneAsView());
    view_stream2.Write("CC", 2);
    {
        std::array<char, 5> buffer{};
        original_stream.Seek(StreamSeekOrigin::Begin, 0);
        original_stream.Read(5, &buffer[0]);
        ASSERT_EQ(buffer[0], 'B');
        ASSERT_EQ(buffer[1], 'B');
        ASSERT_EQ(buffer[2], 'B');
        ASSERT_EQ(buffer[3], 'C');
        ASSERT_EQ(buffer[4], 'C');
    }
    {
        std::array<char, 5> buffer{};
        view_stream1.Seek(StreamSeekOrigin::Begin, 0);
        view_stream1.Read(5, &buffer[0]);
        ASSERT_EQ(buffer[0], 'B');
        ASSERT_EQ(buffer[1], 'B');
        ASSERT_EQ(buffer[2], 'B');
        ASSERT_EQ(buffer[3], 'C');
        ASSERT_EQ(buffer[4], 'C');
    }
}
