#include <gtest/gtest.h>
#include <array>
#include <zaf/base/error/precondition_error.h>
#include <zaf/base/windows/global_mem.h>
#include <zaf/io/stream/memory_stream.h>

using namespace zaf;

TEST(GlobalMemStreamTest, CreateFromGlobalMem_Precondition) {
    ASSERT_THROW(MemoryStream::CreateFromGlobalMem(GlobalMem{}), PreconditionError);
}


TEST(GlobalMemStreamTest, CreateFromGlobalMem_Destruction) {

    // Movable flag is used so that GlobalFlags won't raise exception, and the test can run 
    // gracefully.
    auto mem = GlobalMem::Alloc(10, GlobalMemFlags::Movable);
    auto handle = mem.Handle();
    {
        auto stream = MemoryStream::CreateFromGlobalMem(std::move(mem));
    }
    UINT flags = GlobalFlags(handle); 
    ASSERT_EQ(flags, GMEM_INVALID_HANDLE);
}


TEST(GlobalMemStreamTest, CreateFromGlobalMem_ReadOnly) {

    auto mem = GlobalMem::FromString(L"Read", GlobalMemFlags::Fixed);
    auto stream = MemoryStream::CreateFromGlobalMem(std::move(mem), StreamAccessMode::Read);

    ASSERT_TRUE(stream.CanRead());
    wchar_t buffer[4]{};
    auto read_size = stream.Read(4 * sizeof(wchar_t), buffer);
    ASSERT_EQ(read_size, 4 * sizeof(wchar_t));
    ASSERT_EQ(buffer[0], L'R');
    ASSERT_EQ(buffer[1], L'e');
    ASSERT_EQ(buffer[2], L'a');
    ASSERT_EQ(buffer[3], L'd');

    ASSERT_FALSE(stream.CanWrite());
    ASSERT_THROW(stream.Write("1234", 4), COMError);
}


TEST(GlobalMemStreamTest, CreateFromGlobalMem_WriteOnly) {

    auto mem = GlobalMem::FromString(L"Write", GlobalMemFlags::Fixed);
    auto handle = mem.Handle();
    auto stream = MemoryStream::CreateFromGlobalMem(std::move(mem), StreamAccessMode::Write);

    ASSERT_FALSE(stream.CanRead());
    std::byte byte{};
    ASSERT_THROW(stream.Read(1, &byte), COMError);

    ASSERT_TRUE(stream.CanWrite());
    stream.Write(L"1234", 4 * sizeof(wchar_t));
    auto pointer = reinterpret_cast<const wchar_t*>(GlobalLock(handle));
    ASSERT_EQ(pointer[0], L'1');
    ASSERT_EQ(pointer[1], L'2');
    ASSERT_EQ(pointer[2], L'3');
    ASSERT_EQ(pointer[3], L'4');
    ASSERT_EQ(pointer[4], L'e');
    GlobalUnlock(handle);
}


TEST(GlobalMemStreamTest, CreateFromGlobalMem_ReadWrite) {

    auto mem = GlobalMem::Alloc(10, GlobalMemFlags::Fixed);
    auto stream = MemoryStream::CreateFromGlobalMem(std::move(mem));

    ASSERT_TRUE(stream.CanRead());
    ASSERT_TRUE(stream.CanWrite());
    stream.Write("from", 4);

    stream.Seek(StreamSeekOrigin::Begin, 0);
    std::array<char, 4> content;
    stream.Read(4, &content[0]);
    ASSERT_EQ(content[0], 'f');
    ASSERT_EQ(content[1], 'r');
    ASSERT_EQ(content[2], 'o');
    ASSERT_EQ(content[3], 'm');
}


TEST(GlobalMemStreamTest, CreateOverGlobalMem_Const_Precondition) {
    const GlobalMem mem;
    ASSERT_THROW(MemoryStream::CreateOverGlobalMem(mem), PreconditionError);
}


TEST(GlobalMemStreamTest, CreateOverGlobalMem_Const_Destruction) {

    const auto mem = GlobalMem::Alloc(10, GlobalMemFlags::Movable);
    auto handle = mem.Handle();
    {
        auto stream = MemoryStream::CreateOverGlobalMem(mem);
    }
    UINT flags = GlobalFlags(handle);
    ASSERT_NE(flags, GMEM_INVALID_HANDLE);
}


TEST(GlobalMemStreamTest, CreateOverGlobalMem_Const_ReadOnly) {

    const auto mem = GlobalMem::FromString(L"Read", GlobalMemFlags::Fixed);
    auto stream = MemoryStream::CreateOverGlobalMem(mem);

    ASSERT_TRUE(stream.CanRead());
    wchar_t buffer[4]{};
    auto read_size = stream.Read(4 * sizeof(wchar_t), buffer);
    ASSERT_EQ(read_size, 4 * sizeof(wchar_t));
    ASSERT_EQ(buffer[0], L'R');
    ASSERT_EQ(buffer[1], L'e');
    ASSERT_EQ(buffer[2], L'a');
    ASSERT_EQ(buffer[3], L'd');

    ASSERT_FALSE(stream.CanWrite());
    ASSERT_THROW(stream.Write("1234", 4), COMError);
}


TEST(GlobalMemStreamTest, CreateOverGlobalMem_Mutable_Precondition) {
    GlobalMem mem;
    ASSERT_THROW(MemoryStream::CreateOverGlobalMem(mem), PreconditionError);
}


TEST(GlobalMemStreamTest, CreateOverGlobalMem_Mutable_Destruction) {

    auto mem = GlobalMem::Alloc(10, GlobalMemFlags::Movable);
    auto handle = mem.Handle();
    {
        auto stream = MemoryStream::CreateOverGlobalMem(mem);
    }
    UINT flags = GlobalFlags(handle);
    ASSERT_NE(flags, GMEM_INVALID_HANDLE);
}


TEST(GlobalMemStreamTest, CreateOverGlobalMem_Mutable_ReadOnly) {

    auto mem = GlobalMem::FromString(L"Read", GlobalMemFlags::Fixed);
    auto stream = MemoryStream::CreateOverGlobalMem(mem, StreamAccessMode::Read);

    ASSERT_TRUE(stream.CanRead());
    wchar_t buffer[4]{};
    auto read_size = stream.Read(4 * sizeof(wchar_t), buffer);
    ASSERT_EQ(read_size, 4 * sizeof(wchar_t));
    ASSERT_EQ(buffer[0], L'R');
    ASSERT_EQ(buffer[1], L'e');
    ASSERT_EQ(buffer[2], L'a');
    ASSERT_EQ(buffer[3], L'd');

    ASSERT_FALSE(stream.CanWrite());
    ASSERT_THROW(stream.Write("1234", 4), COMError);
}


TEST(GlobalMemStreamTest, CreateOverGlobalMem_Mutable_WriteOnly) {

    auto mem = GlobalMem::FromString(L"Write", GlobalMemFlags::Fixed);
    auto stream = MemoryStream::CreateOverGlobalMem(mem, StreamAccessMode::Write);

    ASSERT_FALSE(stream.CanRead());
    std::byte byte{};
    ASSERT_THROW(stream.Read(1, &byte), COMError);

    ASSERT_TRUE(stream.CanWrite());
    stream.Write(L"1234", 4 * sizeof(wchar_t));
    auto mem_lock = mem.Lock();
    auto pointer = reinterpret_cast<const wchar_t*>(mem_lock.Pointer());
    ASSERT_EQ(pointer[0], L'1');
    ASSERT_EQ(pointer[1], L'2');
    ASSERT_EQ(pointer[2], L'3');
    ASSERT_EQ(pointer[3], L'4');
    ASSERT_EQ(pointer[4], L'e');
}


TEST(GlobalMemStreamTest, CreateOverGlobalMem_Mutable_ReadWrite) {

    auto mem = GlobalMem::Alloc(10, GlobalMemFlags::Fixed);
    auto stream = MemoryStream::CreateOverGlobalMem(mem, StreamAccessMode::ReadWrite);

    ASSERT_TRUE(stream.CanRead());
    ASSERT_TRUE(stream.CanWrite());
    stream.Write("from", 4);

    stream.Seek(StreamSeekOrigin::Begin, 0);
    std::array<char, 4> content;
    stream.Read(4, &content[0]);
    ASSERT_EQ(content[0], 'f');
    ASSERT_EQ(content[1], 'r');
    ASSERT_EQ(content[2], 'o');
    ASSERT_EQ(content[3], 'm');
}
