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


TEST(GlobalMemStreamTest, CreateFromGlobalMem) {

    auto mem = GlobalMem::Alloc(10, GlobalMemFlags::Fixed);
    auto stream = MemoryStream::CreateFromGlobalMem(std::move(mem));

    ASSERT_TRUE(stream.CanWrite());
    stream.Write("from", 4);

    stream.Seek(SeekOrigin::Begin, 0);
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


TEST(GlobalMemStreamTest, CreateOverGlobalMem_Const) {

    const auto mem = GlobalMem::FromString(L"tees", GlobalMemFlags::Fixed);
    auto stream = MemoryStream::CreateOverGlobalMem(mem);
    ASSERT_FALSE(stream.CanWrite());

    wchar_t buffer[4]{};
    auto read_size = stream.Read(4 * sizeof(wchar_t), buffer);
    ASSERT_EQ(read_size, 4 * sizeof(wchar_t));

    ASSERT_EQ(buffer[0], L't');
    ASSERT_EQ(buffer[1], L'e');
    ASSERT_EQ(buffer[2], L'e');
    ASSERT_EQ(buffer[3], L's');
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


TEST(GlobalMemStreamTest, CreateOverGlobalMem_Mutable) {

    auto mem = GlobalMem::Alloc(10, GlobalMemFlags::Fixed);
    auto stream = MemoryStream::CreateOverGlobalMem(mem);
    ASSERT_TRUE(stream.CanWrite());
    stream.Write("112", 3);

    auto mem_lock = mem.Lock();
    auto pointer = reinterpret_cast<const char*>(mem_lock.Pointer());
    ASSERT_EQ(pointer[0], '1');
    ASSERT_EQ(pointer[1], '1');
    ASSERT_EQ(pointer[2], '2');
}
