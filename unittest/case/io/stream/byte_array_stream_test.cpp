#include <gtest/gtest.h>
#include <zaf/base/error/precondition_error.h>
#include <zaf/io/stream/memory_stream.h>

using namespace zaf;

TEST(ByteArrayStreamTest, Create_InitialSize) {

    auto stream = MemoryStream::FromMemory(0);
    ASSERT_EQ(stream.Size(), 0);
    ASSERT_EQ(stream.Position(), 0);
    ASSERT_TRUE(stream.CanWrite());
    //The underlying buffer is null if the size is 0.
    ASSERT_EQ(stream.GetBuffer().data(), nullptr);

    stream = MemoryStream::FromMemory(1);
    ASSERT_EQ(stream.Size(), 1);
    ASSERT_EQ(stream.Position(), 0);
    ASSERT_TRUE(stream.CanWrite());
    ASSERT_NE(stream.GetBuffer().data(), nullptr);
}


TEST(ByteArrayStreamTest, Create_CopyMemory) {

    ASSERT_THROW(MemoryStream::FromMemory(nullptr, 1), PreconditionError);

    auto stream = MemoryStream::FromMemory("0", 0);
    ASSERT_EQ(stream.Size(), 0);
    ASSERT_EQ(stream.Position(), 0);
    ASSERT_TRUE(stream.CanWrite());
    ASSERT_EQ(stream.GetBuffer().data(), nullptr);

    stream = MemoryStream::FromMemory("123", 1);
    ASSERT_EQ(stream.Size(), 1);
    ASSERT_EQ(stream.Position(), 0);
    ASSERT_TRUE(stream.CanWrite());
    ASSERT_NE(stream.GetBuffer().data(), nullptr);
}


TEST(ByteArrayStreamTest, Write) {

    auto stream = MemoryStream::FromMemory(0);
    ASSERT_EQ(stream.Write("01234", 5), 5);

    auto buffer = stream.GetBuffer();
    std::string_view actual{ 
        reinterpret_cast<const char*>(buffer.data()), 
        buffer.size()
    };
    ASSERT_EQ(actual, "01234");
}