#include <gtest/gtest.h>
#include <array>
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

TEST(ByteArrayStreamTest, Create_ZeroSize) {

    auto stream = MemoryStream::Create(0);
    ASSERT_EQ(stream.Size(), 0);
    ASSERT_EQ(stream.Position(), 0);
    //The underlying buffer is null if the size is 0.
    ASSERT_EQ(stream.GetBuffer(), nullptr);

    ASSERT_TRUE(stream.CanWrite());
    auto write_size = stream.Write("write", 5);
    ASSERT_EQ(write_size, 5);
    ASSERT_EQ(stream.Size(), 5);
    ASSERT_NE(stream.GetBuffer(), nullptr);

    ASSERT_TRUE(stream.CanRead());
    stream.Seek(zaf::StreamSeekOrigin::Begin, 0);
    std::array<char, 5> buffer{};
    stream.Read(5, &buffer[0]);
    ASSERT_EQ(buffer[0], 'w');
    ASSERT_EQ(buffer[1], 'r');
    ASSERT_EQ(buffer[2], 'i');
    ASSERT_EQ(buffer[3], 't');
    ASSERT_EQ(buffer[4], 'e');
}


TEST(ByteArrayStreamTest, Create_NoneZeroSize) {

    auto stream = MemoryStream::Create(1);
    ASSERT_EQ(stream.Size(), 1);
    ASSERT_EQ(stream.Position(), 0);
    ASSERT_NE(stream.GetBuffer(), nullptr);

    ASSERT_TRUE(stream.CanWrite());
    auto write_size = stream.Write("lkj", 3);
    ASSERT_EQ(write_size, 3);

    ASSERT_TRUE(stream.CanRead());
    stream.Seek(zaf::StreamSeekOrigin::Begin, 0);
    std::array<char, 3> buffer{};
    stream.Read(3, &buffer[0]);
    ASSERT_EQ(buffer[0], 'l');
    ASSERT_EQ(buffer[1], 'k');
    ASSERT_EQ(buffer[2], 'j');
    
    std::string_view actual{
        reinterpret_cast<const char*>(stream.GetBuffer()),
        stream.Size()
    };
    ASSERT_EQ(actual, "lkj");
}


TEST(ByteArrayStreamTest, CreateFromMemory_Precondition) {
    ASSERT_THROW(MemoryStream::CreateFromMemory(nullptr, 1), PreconditionError);
}


TEST(ByteArrayStreamTest, CreateFromMemory_ZeroSize) {

    auto stream = MemoryStream::CreateFromMemory("0", 0);
    ASSERT_EQ(stream.Size(), 0);
    ASSERT_EQ(stream.Position(), 0);
    ASSERT_TRUE(stream.CanRead());
    ASSERT_TRUE(stream.CanWrite());
    ASSERT_EQ(stream.GetBuffer(), nullptr);

    stream.Write("ext", 3);
    ASSERT_EQ(stream.Size(), 3);
    auto buffer = reinterpret_cast<const char*>(stream.GetBuffer());
    ASSERT_NE(buffer, nullptr);
    ASSERT_EQ(buffer[0], 'e');
    ASSERT_EQ(buffer[1], 'x');
    ASSERT_EQ(buffer[2], 't');
}


TEST(ByteArrayStreamTest, CreateFromMemory_ReadOnly) {

    auto stream = MemoryStream::CreateFromMemory("Read", 4, StreamAccessMode::Read);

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


TEST(ByteArrayStreamTest, CreateFromMemory_WriteOnly) {

    auto stream = MemoryStream::CreateFromMemory("Write", 5, StreamAccessMode::Write);

    ASSERT_FALSE(stream.CanRead());
    std::byte byte{};
    ASSERT_THROW(stream.Read(1, &byte), COMError);

    ASSERT_TRUE(stream.CanWrite());
    stream.Write("1234", 4);
    auto pointer = reinterpret_cast<const char*>(stream.GetBuffer());
    ASSERT_EQ(pointer[0], '1');
    ASSERT_EQ(pointer[1], '2');
    ASSERT_EQ(pointer[2], '3');
    ASSERT_EQ(pointer[3], '4');
    ASSERT_EQ(pointer[4], 'e');
}


TEST(ByteArrayStreamTest, CreateFromMemory_EnsureNotWriteToSource) {

    std::string source("AAAA");
    auto stream = MemoryStream::CreateFromMemory(source.data(), source.size());

    stream.Write("BBBB", 4);
    ASSERT_EQ(source, "AAAA");
}


TEST(ByteArrayStreamTest, CloneAsView_BasicInfo) {

    auto original_stream = MemoryStream::CreateFromMemory("AAAA", 4, StreamAccessMode::Read);

    auto view_stream1 = AsMemoryStream(original_stream.CloneAsView());
    ASSERT_EQ(original_stream.GetBuffer(), view_stream1.GetBuffer());
    ASSERT_EQ(original_stream.Size(), view_stream1.Size());
    ASSERT_EQ(original_stream.AccessMode(), view_stream1.AccessMode());
    
    auto view_stream2 = AsMemoryStream(view_stream1.CloneAsView());
    ASSERT_EQ(original_stream.GetBuffer(), view_stream2.GetBuffer());
    ASSERT_EQ(original_stream.Size(), view_stream2.Size());
    ASSERT_EQ(original_stream.AccessMode(), view_stream2.AccessMode());
}


TEST(ByteArrayStreamTest, CloneAsView_SeekPosition) {

    auto original_stream = MemoryStream::CreateFromMemory("AAAA", 4);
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


TEST(ByteArrayStreamTest, CloneAsView_WriteToSameBuffer) {

    auto original_stream = MemoryStream::CreateFromMemory("AAAA", 4);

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