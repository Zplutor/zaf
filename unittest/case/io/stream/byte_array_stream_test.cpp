#include <gtest/gtest.h>
#include <zaf/base/error/precondition_error.h>
#include <zaf/io/stream/memory_stream.h>

using namespace zaf;

TEST(ByteArrayStreamTest, Create_InitialSize) {

    auto stream = MemoryStream::Create(0);
    ASSERT_EQ(stream.Size(), 0);
    ASSERT_EQ(stream.Position(), 0);
    ASSERT_TRUE(stream.CanWrite());
    //The underlying buffer is null if the size is 0.
    ASSERT_EQ(stream.GetBuffer(), nullptr);

    stream = MemoryStream::Create(1);
    ASSERT_EQ(stream.Size(), 1);
    ASSERT_EQ(stream.Position(), 0);
    ASSERT_TRUE(stream.CanWrite());
    ASSERT_NE(stream.GetBuffer(), nullptr);
}


TEST(ByteArrayStreamTest, Create_CopyMemory) {

    ASSERT_THROW(MemoryStream::CreateFromMemory(nullptr, 1), PreconditionError);

    auto stream = MemoryStream::CreateFromMemory("0", 0);
    ASSERT_EQ(stream.Size(), 0);
    ASSERT_EQ(stream.Position(), 0);
    ASSERT_TRUE(stream.CanWrite());
    ASSERT_EQ(stream.GetBuffer(), nullptr);

    stream = MemoryStream::CreateFromMemory("123", 1);
    ASSERT_EQ(stream.Size(), 1);
    ASSERT_EQ(stream.Position(), 0);
    ASSERT_TRUE(stream.CanWrite());
    ASSERT_NE(stream.GetBuffer(), nullptr);
}


TEST(ByteArrayStreamTest, Write) {

    auto stream = MemoryStream::Create(0);
    ASSERT_EQ(stream.Write("01234", 5), 5);

    std::string_view actual{ 
        reinterpret_cast<const char*>(stream.GetBuffer()), 
        stream.Size()
    };
    ASSERT_EQ(actual, "01234");
}