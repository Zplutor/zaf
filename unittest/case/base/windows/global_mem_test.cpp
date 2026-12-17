#include <utility>
#include <gtest/gtest.h>
#include <zaf/base/error/invalid_data_error.h>
#include <zaf/base/error/precondition_error.h>
#include <zaf/base/windows/win32_error.h>
#include <zaf/base/windows/global_mem.h>

using namespace zaf;

static_assert(!std::is_copy_constructible_v<zaf::GlobalMem>);
static_assert(!std::is_copy_assignable_v<zaf::GlobalMem>);
static_assert(std::is_move_constructible_v<zaf::GlobalMem>);
static_assert(std::is_move_assignable_v<zaf::GlobalMem>);

static_assert(!std::is_copy_constructible_v<GlobalMemLock<LPVOID>>);
static_assert(!std::is_copy_assignable_v<GlobalMemLock<LPVOID>>);
static_assert(std::is_move_constructible_v<GlobalMemLock<LPVOID>>);
static_assert(std::is_move_assignable_v<GlobalMemLock<LPVOID>>);

static_assert(!std::is_copy_constructible_v<GlobalMemLock<LPCVOID>>);
static_assert(!std::is_copy_assignable_v<GlobalMemLock<LPCVOID>>);
static_assert(std::is_move_constructible_v<GlobalMemLock<LPCVOID>>);
static_assert(std::is_move_assignable_v<GlobalMemLock<LPCVOID>>);

static_assert(std::is_same_v<decltype(std::declval<GlobalMem&>().Lock()), GlobalMemLock<LPVOID>>);
static_assert(std::is_same_v<
    decltype(std::declval<const GlobalMem&>().Lock()),
    GlobalMemLock<LPCVOID>>);


/*
Allocating a zero size fixed GlobalMem will return a valid instance with a non-zero size.
*/
TEST(GlobalMemTest, AllocFixed_ZeroSize) {

    auto global_mem = GlobalMem::AllocFixed(0);
    ASSERT_TRUE(global_mem);
    ASSERT_FALSE(global_mem.IsDiscarded());
    ASSERT_GT(global_mem.Size(), 0);
}


TEST(GlobalMemTest, AllocFixed_ZeroInit) {

    auto global_mem = GlobalMem::AllocFixed(10);
    ASSERT_TRUE(global_mem);
    ASSERT_FALSE(global_mem.IsDiscarded());

    auto size = global_mem.Size();
    ASSERT_GE(size, 10);

    auto lock = global_mem.Lock();
    auto pointer = reinterpret_cast<const unsigned char*>(lock.Pointer());
    for (std::size_t i = 0; i < size; ++i) {
        ASSERT_EQ(pointer[i], 0);
    }
}


TEST(GlobalMemTest, AllocFixed_NoZeroInit) {

    auto global_mem = GlobalMem::AllocFixed(4096, GlobalMemFlags::NoZeroInit);
    ASSERT_TRUE(global_mem);
    ASSERT_FALSE(global_mem.IsDiscarded());

    auto size = global_mem.Size();
    ASSERT_GE(size, 4096);

    auto lock = global_mem.Lock();
    auto pointer = reinterpret_cast<const unsigned char*>(lock.Pointer());
    bool has_non_zero_byte = false;
    for (std::size_t i = 0; i < size; ++i) {
        if (pointer[i] != 0) {
            has_non_zero_byte = true;
            break;
        }
    }
    ASSERT_TRUE(has_non_zero_byte);
}


/*
For a fixed global memory, the value of the returned pointer is equal to the value of handle.
*/
TEST(GlobalMemTest, AllocFixed_Pointer) {

    auto global_mem = GlobalMem::AllocFixed(10);
    auto lock = global_mem.Lock();
    ASSERT_EQ(lock.Pointer(), global_mem.Handle());
}


TEST(GlobalMemTest, AllocMovable_ZeroSize) {

    auto mem = GlobalMem::AllocMovable(0);
    ASSERT_TRUE(mem);
    ASSERT_TRUE(mem.IsDiscarded());
    ASSERT_EQ(mem.Size(), 0);
    ASSERT_THROW(mem.Lock().Pointer(), Win32Error);
}


TEST(GlobalMemTest, AllocMovable_ZeroInit) {

    auto global_mem = GlobalMem::AllocMovable(10);
    ASSERT_TRUE(global_mem);
    ASSERT_FALSE(global_mem.IsDiscarded());

    auto size = global_mem.Size();
    ASSERT_GE(size, 10);

    auto lock = global_mem.Lock();
    auto pointer = reinterpret_cast<const unsigned char*>(lock.Pointer());
    for (std::size_t i = 0; i < size; ++i) {
        ASSERT_EQ(pointer[i], 0);
    }
}


TEST(GlobalMemTest, AllocMovable_NoZeroInit) {

    auto global_mem = GlobalMem::AllocMovable(4096, GlobalMemFlags::NoZeroInit);
    ASSERT_TRUE(global_mem);
    ASSERT_FALSE(global_mem.IsDiscarded());

    auto size = global_mem.Size();
    ASSERT_GE(size, 4096);

    auto lock = global_mem.Lock();
    auto pointer = reinterpret_cast<const unsigned char*>(lock.Pointer());
    bool has_non_zero_byte = false;
    for (std::size_t i = 0; i < size; ++i) {
        if (pointer[i] != 0) {
            has_non_zero_byte = true;
            break;
        }
    }
    ASSERT_TRUE(has_non_zero_byte);
}


/*
For a movable global memory, the value of the returned pointer is not equal to the value of handle.
*/
TEST(GlobalMemTest, AllocMovable_Pointer) {

    auto global_mem = GlobalMem::AllocMovable(10);
    auto lock = global_mem.Lock();
    ASSERT_NE(lock.Pointer(), global_mem.Handle());
}


TEST(GlobalMemTest, AllocFixedFromString_EmptyString) {

    auto mem = GlobalMem::AllocFixedFromString(std::wstring_view{});
    ASSERT_TRUE(mem);
    ASSERT_GE(mem.Size(), 2);

    auto lock = mem.Lock();
    auto pointer = reinterpret_cast<const wchar_t*>(lock.Pointer());
    ASSERT_EQ(pointer[0], L'\0');
}


TEST(GlobalMemTest, AllocFixedFromString_NonEmptyString) {

    {
        auto mem = GlobalMem::AllocFixedFromString(L"abc");
        ASSERT_TRUE(mem);
        ASSERT_GE(mem.Size(), 8);

        auto lock = mem.Lock();
        auto pointer = reinterpret_cast<const wchar_t*>(lock.Pointer());
        ASSERT_EQ(pointer[0], L'a');
        ASSERT_EQ(pointer[1], L'b');
        ASSERT_EQ(pointer[2], L'c');
        ASSERT_EQ(pointer[3], L'\0');
    }

    // The string is not null-terminated.
    {
        auto mem = GlobalMem::AllocFixedFromString(std::wstring_view{ L"abcdefg", 3 });
        ASSERT_TRUE(mem);
        ASSERT_GE(mem.Size(), 8);

        auto lock = mem.Lock();
        auto pointer = reinterpret_cast<const wchar_t*>(lock.Pointer());
        ASSERT_EQ(pointer[0], L'a');
        ASSERT_EQ(pointer[1], L'b');
        ASSERT_EQ(pointer[2], L'c');
        ASSERT_EQ(pointer[3], L'\0');
    }
}


TEST(GlobalMemTest, AllocFixedFromString_NullTerminatorBeforeEnd) {

    std::wstring string(L"ab\0cdefg", 8);
    auto mem = GlobalMem::AllocFixedFromString(string);
    ASSERT_TRUE(mem);

    auto mem_size = mem.Size();
    ASSERT_GE(mem_size, 6);

    auto lock = mem.Lock();
    auto pointer = reinterpret_cast<const wchar_t*>(lock.Pointer());
    ASSERT_EQ(pointer[0], L'a');
    ASSERT_EQ(pointer[1], L'b');
    ASSERT_EQ(pointer[2], L'\0');

    // Ensure the extra memory is zero initialized.
    auto byte_pointer = reinterpret_cast<const unsigned char*>(lock.Pointer());
    for (std::size_t i = 6; i < mem_size; ++i) {
        ASSERT_EQ(byte_pointer[i], 0);
    }
}


TEST(GlobalMemTest, AllocMovableFromString_EmptyString) {

    auto mem = GlobalMem::AllocMovableFromString(std::wstring_view{});
    ASSERT_TRUE(mem);
    ASSERT_GE(mem.Size(), 2);

    auto lock = mem.Lock();
    auto pointer = reinterpret_cast<const wchar_t*>(lock.Pointer());
    ASSERT_EQ(pointer[0], L'\0');
}


TEST(GlobalMemTest, AllocMovableFromString_NonEmptyString) {

    {
        auto mem = GlobalMem::AllocMovableFromString(L"abc");
        ASSERT_TRUE(mem);
        ASSERT_GE(mem.Size(), 8);

        auto lock = mem.Lock();
        auto pointer = reinterpret_cast<const wchar_t*>(lock.Pointer());
        ASSERT_EQ(pointer[0], L'a');
        ASSERT_EQ(pointer[1], L'b');
        ASSERT_EQ(pointer[2], L'c');
        ASSERT_EQ(pointer[3], L'\0');
    }

    // The string is not null-terminated.
    {
        auto mem = GlobalMem::AllocMovableFromString(std::wstring_view{ L"abcdefg", 3 });
        ASSERT_TRUE(mem);
        ASSERT_GE(mem.Size(), 8);

        auto lock = mem.Lock();
        auto pointer = reinterpret_cast<const wchar_t*>(lock.Pointer());
        ASSERT_EQ(pointer[0], L'a');
        ASSERT_EQ(pointer[1], L'b');
        ASSERT_EQ(pointer[2], L'c');
        ASSERT_EQ(pointer[3], L'\0');
    }
}


TEST(GlobalMemTest, AllocMovableFromString_NullTerminatorBeforeEnd) {

    std::wstring string(L"ab\0cdefg", 8);
    auto mem = GlobalMem::AllocMovableFromString(string);
    ASSERT_TRUE(mem);

    auto mem_size = mem.Size();
    ASSERT_GE(mem_size, 6);

    auto lock = mem.Lock();
    auto pointer = reinterpret_cast<const wchar_t*>(lock.Pointer());
    ASSERT_EQ(pointer[0], L'a');
    ASSERT_EQ(pointer[1], L'b');
    ASSERT_EQ(pointer[2], L'\0');

    // Ensure the extra memory is zero initialized.
    auto byte_pointer = reinterpret_cast<const unsigned char*>(lock.Pointer());
    for (std::size_t i = 6; i < mem_size; ++i) {
        ASSERT_EQ(byte_pointer[i], 0);
    }
}


TEST(GlobalMemTest, DefaultConstructor) {
    GlobalMem mem;
    ASSERT_FALSE(mem);
    ASSERT_EQ(mem.Handle(), nullptr);
}


TEST(GlobalMemTest, Constructor_Precondition) {
    ASSERT_THROW(GlobalMem(nullptr), PreconditionError);
}


TEST(GlobalMemTest, Constructor_ValidHandle) {

    HGLOBAL handle = GlobalAlloc(GMEM_MOVEABLE, 10);
    {
        GlobalMem mem{ handle };
        ASSERT_TRUE(mem);
        ASSERT_EQ(mem.Handle(), handle);
    }
    auto flags = GlobalFlags(handle);
    ASSERT_EQ(flags, GMEM_INVALID_HANDLE);
}


TEST(GlobalMemTest, MoveConstructor) {

    auto source = GlobalMem::AllocMovableFromString(L"move");
    auto handle = source.Handle();

    GlobalMem destination{ std::move(source) };

    ASSERT_FALSE(source);
    ASSERT_EQ(source.Handle(), nullptr);
    ASSERT_TRUE(destination);
    ASSERT_EQ(destination.Handle(), handle);
    ASSERT_EQ(destination.InterpretAsString(), L"move");
}


TEST(GlobalMemTest, MoveConstructor_Null) {

    GlobalMem source;
    GlobalMem destination{ std::move(source) };

    ASSERT_FALSE(source);
    ASSERT_FALSE(destination);
}


TEST(GlobalMemTest, MoveAssignment) {

    auto source = GlobalMem::AllocMovableFromString(L"move");
    auto source_handle = source.Handle();

    auto destination = GlobalMem::AllocMovable(8);
    auto destination_handle = destination.Handle();

    destination = std::move(source);

    ASSERT_FALSE(source);
    ASSERT_EQ(source.Handle(), nullptr);
    ASSERT_TRUE(destination);
    ASSERT_EQ(destination.Handle(), source_handle);
    ASSERT_EQ(destination.InterpretAsString(), L"move");
    ASSERT_EQ(GlobalFlags(destination_handle), GMEM_INVALID_HANDLE);
}


TEST(GlobalMemTest, MoveAssignment_FromNull) {

    auto destination = GlobalMem::AllocMovableFromString(L"old");
    auto destination_handle = destination.Handle();

    GlobalMem source;
    destination = std::move(source);

    ASSERT_FALSE(source);
    ASSERT_FALSE(destination);
    ASSERT_EQ(GlobalFlags(destination_handle), GMEM_INVALID_HANDLE);
}


TEST(GlobalMemTest, MoveAssignment_ToNull) {

    GlobalMem destination;
    auto source = GlobalMem::AllocMovableFromString(L"move");
    auto source_handle = source.Handle();

    destination = std::move(source);

    ASSERT_FALSE(source);
    ASSERT_EQ(destination.Handle(), source_handle);
    ASSERT_EQ(destination.InterpretAsString(), L"move");
}


TEST(GlobalMemTest, MoveAssignment_NullToNull) {

    GlobalMem source;
    GlobalMem destination;
    destination = std::move(source);

    ASSERT_FALSE(source);
    ASSERT_FALSE(destination);
}


TEST(GlobalMemTest, MoveAssignment_Self) {

    auto mem = GlobalMem::AllocMovableFromString(L"move");
    auto handle = mem.Handle();

    mem = std::move(mem);

    ASSERT_TRUE(mem);
    ASSERT_EQ(mem.Handle(), handle);
    ASSERT_EQ(mem.InterpretAsString(), L"move");
}


TEST(GlobalMemTest, Size_Precondition) {

    GlobalMem mem;
    ASSERT_THROW(mem.Size(), PreconditionError);
}


TEST(GlobalMemTest, ReAlloc_Precondition) {

    GlobalMem mem;
    ASSERT_THROW(mem.ReAlloc(1), PreconditionError);
}


/*
According to the documentation, a fixed global memory can only be reallocated in place, which means
the starting address of the memory will not changed. So the reallocation may fail if the starting
address of the memory can not be retained, no matter the new size is smaller or larger than the
original size.
*/
TEST(GlobalMemTest, ReAlloc_Fixed) {

    // After test, a large enough memory won't fail when reallocating to a smaller size. So we use
    // 4096 here for the initial size.
    auto mem = zaf::GlobalMem::AllocFixed(4096);
    auto lock = mem.Lock();
    auto pointer = lock.Pointer();
    std::memset(pointer, 'A', 4096);

    // Reallocate to a smaller size.
    ASSERT_NO_THROW(mem.ReAlloc(3));
    ASSERT_EQ(mem.Size(), 3);
    ASSERT_EQ((std::string_view{ reinterpret_cast<const char*>(pointer), 3 }), "AAA");

    // Reallocate back to a larger size.
    ASSERT_NO_THROW(mem.ReAlloc(1024));
    ASSERT_EQ(mem.Size(), 1024);
}


TEST(GlobalMemTest, ReAlloc_Movable) {

    auto mem = zaf::GlobalMem::AllocMovable(10);

    ASSERT_NO_THROW(mem.ReAlloc(20));
    ASSERT_GE(mem.Size(), 20);

    ASSERT_NO_THROW(mem.ReAlloc(100));
    ASSERT_GE(mem.Size(), 100);
}


TEST(GlobalMemTest, ReAlloc_ZeroInit) {

    auto mem = zaf::GlobalMem::AllocMovableFromString(L"12");
    mem.ReAlloc(4096);
    ASSERT_GE(mem.Size(), 4096);

    auto lock = mem.Lock();
    auto wchar_pointer = reinterpret_cast<const wchar_t*>(lock.Pointer());
    ASSERT_EQ(wchar_pointer[0], L'1');
    ASSERT_EQ(wchar_pointer[1], L'2');
    ASSERT_EQ(wchar_pointer[2], L'\0');

    auto char_pointer = reinterpret_cast<const char*>(lock.Pointer());
    for (std::size_t i = 6; i < mem.Size(); ++i) {
        ASSERT_EQ(char_pointer[i], 0);
    }
}


TEST(GlobalMemTest, ReAlloc_NoZeroInit) {

    auto mem = zaf::GlobalMem::AllocMovableFromString(L"12");
    mem.ReAlloc(4096, GlobalMemFlags::NoZeroInit);
    ASSERT_GE(mem.Size(), 4096);

    auto lock = mem.Lock();
    auto wchar_pointer = reinterpret_cast<const wchar_t*>(lock.Pointer());
    ASSERT_EQ(wchar_pointer[0], L'1');
    ASSERT_EQ(wchar_pointer[1], L'2');
    ASSERT_EQ(wchar_pointer[2], L'\0');

    auto char_pointer = reinterpret_cast<const char*>(lock.Pointer());
    bool has_non_zero_byte = false;
    for (std::size_t i = 6; i < mem.Size(); ++i) {
        if ((char_pointer[i] != 0)) {
            has_non_zero_byte = true;
            break;
        }
    }
    ASSERT_TRUE(has_non_zero_byte);
}


TEST(GlobalMemTest, IsDiscarded_Precondition) {

    GlobalMem mem;
    ASSERT_THROW(mem.IsDiscarded(), PreconditionError);
}


TEST(GlobalMemTest, Lock_Precondition) {

    GlobalMem mem;
    ASSERT_THROW(mem.Lock().Pointer(), PreconditionError);

    const GlobalMem const_mem;
    ASSERT_THROW(const_mem.Lock().Pointer(), PreconditionError);
}


TEST(GlobalMemTest, Lock_LockCount) {

    auto memory = zaf::GlobalMem::AllocMovable(10);
    UINT flags{};
    {
        auto lock1 = memory.Lock();
        flags = GlobalFlags(memory.Handle());
        ASSERT_EQ(flags & GMEM_LOCKCOUNT, 1);

        {
            auto lock2 = memory.Lock();
            flags = GlobalFlags(memory.Handle());
            ASSERT_EQ(flags & GMEM_LOCKCOUNT, 2);
        }

        flags = GlobalFlags(memory.Handle());
        ASSERT_EQ(flags & GMEM_LOCKCOUNT, 1);
    }

    flags = GlobalFlags(memory.Handle());
    ASSERT_EQ(flags & GMEM_LOCKCOUNT, 0);
}


TEST(GlobalMemTest, InterpretAsString_Precondition) {

    GlobalMem mem;
    ASSERT_THROW(mem.InterpretAsString(), PreconditionError);
}


TEST(GlobalMemTest, InterpretAsString_DiscardedMemory) {

    auto mem = GlobalMem::AllocMovable(0);
    ASSERT_TRUE(mem.IsDiscarded());

    // Win32Error should be thrown rather than InvalidDataError.
    ASSERT_THROW(mem.InterpretAsString(), Win32Error);
}


TEST(GlobalMemTest, InterpretAsString_InvalidSize) {

    {
        auto mem = GlobalMem::AllocFixed(0);
        ASSERT_THROW(mem.InterpretAsString(), InvalidDataError);
    }

    {
        auto mem = GlobalMem::AllocFixed(1);
        ASSERT_THROW(mem.InterpretAsString(), InvalidDataError);
    }
}


TEST(GlobalMemTest, InterpretAsString_EmptyString) {

    {
        auto mem = GlobalMem::AllocFixed(2);
        auto string = mem.InterpretAsString();
        ASSERT_EQ(string, L"");
    }

    {
        auto mem = GlobalMem::AllocFixed(3);
        auto string = mem.InterpretAsString();
        ASSERT_EQ(string, L"");
    }

    {
        auto mem = GlobalMem::AllocFixed(4);
        auto string = mem.InterpretAsString();
        ASSERT_EQ(string, L"");
    }
}


TEST(GlobalMemTest, InterpretAsString_ValueString) {

    auto mem = GlobalMem::AllocFixedFromString(L"Valid");
    auto string = mem.InterpretAsString();
    ASSERT_EQ(string, L"Valid");
}


TEST(GlobalMemTest, InterpretAsString_NullTerminatorBeforeEnd) {

    {
        auto mem = GlobalMem::AllocFixed(8);
        {
            auto lock = mem.Lock();
            auto pointer = reinterpret_cast<wchar_t*>(lock.Pointer());
            wcscpy_s(pointer, 2, L"a");
        }
        auto string = mem.InterpretAsString();
        ASSERT_EQ(string, L"a");
    }

    {
        auto mem = GlobalMem::AllocFixed(9);
        {
            auto lock = mem.Lock();
            auto pointer = reinterpret_cast<wchar_t*>(lock.Pointer());
            wcscpy_s(pointer, 4, L"abc");
        }
        auto string = mem.InterpretAsString();
        ASSERT_EQ(string, L"abc");
    }
}


TEST(GlobalMemTest, InterpretAsString_InvalidData) {

    {
        auto mem = GlobalMem::AllocFixed(3);
        {
            auto lock = mem.Lock();
            auto pointer = reinterpret_cast<char*>(lock.Pointer());
            pointer[0] = 'a';
        }
        ASSERT_THROW(mem.InterpretAsString(), InvalidDataError);
    }

    {
        auto mem = GlobalMem::AllocFixed(3);
        {
            auto lock = mem.Lock();
            auto pointer = reinterpret_cast<wchar_t*>(lock.Pointer());
            pointer[0] = L'a';
        }
        ASSERT_THROW(mem.InterpretAsString(), InvalidDataError);
    }

    {
        auto mem = GlobalMem::AllocFixed(6);
        {
            auto lock = mem.Lock();
            auto pointer = reinterpret_cast<wchar_t*>(lock.Pointer());
            pointer[0] = L'a';
            pointer[1] = L'b';
            pointer[2] = L'c';
        }
        ASSERT_THROW(mem.InterpretAsString(), InvalidDataError);
    }

    {
        auto mem = GlobalMem::AllocFixed(7);
        {
            auto lock = mem.Lock();
            auto pointer = reinterpret_cast<wchar_t*>(lock.Pointer());
            pointer[0] = L'a';
            pointer[1] = L'b';
            pointer[2] = L'c';
        }
        ASSERT_THROW(mem.InterpretAsString(), InvalidDataError);
    }
}