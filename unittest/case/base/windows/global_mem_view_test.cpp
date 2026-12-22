#include <utility>
#include <gtest/gtest.h>
#include <zaf/base/error/precondition_error.h>
#include <zaf/base/windows/global_mem.h>
#include <zaf/base/windows/global_mem_view.h>

using namespace zaf;

static_assert(!std::is_copy_constructible_v<zaf::GlobalMemView>);
static_assert(!std::is_copy_assignable_v<zaf::GlobalMemView>);
static_assert(std::is_move_constructible_v<zaf::GlobalMemView>);
static_assert(std::is_move_assignable_v<zaf::GlobalMemView>);


TEST(GlobalMemViewTest, DefaultConstructor) {
    GlobalMemView view;
    ASSERT_FALSE(view);
    ASSERT_EQ(view->Handle(), nullptr);
}


TEST(GlobalMemViewTest, Constructor_Precondition) {
    ASSERT_THROW(GlobalMemView(nullptr), PreconditionError);
}


TEST(GlobalMemViewTest, Constructor_ValidHandle) {

    auto global_mem = GlobalMem::AllocMovableFromString(L"view");
    auto handle = global_mem.Handle();
    {
        GlobalMemView view{ handle };
        ASSERT_TRUE(view);
        ASSERT_EQ(view->Handle(), handle);
        ASSERT_EQ((*view).Handle(), handle);
        ASSERT_EQ(view->InterpretAsString(), L"view");
    }
    ASSERT_NE(GlobalFlags(handle), GMEM_INVALID_HANDLE);
    ASSERT_EQ(global_mem.Handle(), handle);
    ASSERT_EQ(global_mem.InterpretAsString(), L"view");
}


TEST(GlobalMemViewTest, MoveConstructor) {

    auto global_mem = GlobalMem::AllocMovableFromString(L"move");
    auto handle = global_mem.Handle();

    GlobalMemView source{ handle };
    GlobalMemView destination{ std::move(source) };

    ASSERT_FALSE(source);
    ASSERT_EQ(source->Handle(), nullptr);
    ASSERT_TRUE(destination);
    ASSERT_EQ(destination->Handle(), handle);
    ASSERT_EQ(destination->InterpretAsString(), L"move");
    ASSERT_NE(GlobalFlags(handle), GMEM_INVALID_HANDLE);
}


TEST(GlobalMemViewTest, MoveConstructor_Null) {

    GlobalMemView source;
    GlobalMemView destination{ std::move(source) };

    ASSERT_FALSE(source);
    ASSERT_FALSE(destination);
}


TEST(GlobalMemViewTest, MoveAssignment) {

    auto source_mem = GlobalMem::AllocMovableFromString(L"move");
    auto source_handle = source_mem.Handle();

    auto destination_mem = GlobalMem::AllocMovable(8);
    auto destination_handle = destination_mem.Handle();

    GlobalMemView source{ source_handle };
    GlobalMemView destination{ destination_handle };

    destination = std::move(source);

    ASSERT_FALSE(source);
    ASSERT_EQ(source->Handle(), nullptr);
    ASSERT_TRUE(destination);
    ASSERT_EQ(destination->Handle(), source_handle);
    ASSERT_EQ(destination->InterpretAsString(), L"move");
    ASSERT_NE(GlobalFlags(source_handle), GMEM_INVALID_HANDLE);
    ASSERT_NE(GlobalFlags(destination_handle), GMEM_INVALID_HANDLE);
}


TEST(GlobalMemViewTest, MoveAssignment_FromNull) {

    auto destination_mem = GlobalMem::AllocMovableFromString(L"old");
    auto destination_handle = destination_mem.Handle();

    GlobalMemView destination{ destination_handle };
    GlobalMemView source;
    destination = std::move(source);

    ASSERT_FALSE(source);
    ASSERT_FALSE(destination);
    ASSERT_NE(GlobalFlags(destination_handle), GMEM_INVALID_HANDLE);
    ASSERT_EQ(destination_mem.InterpretAsString(), L"old");
}


TEST(GlobalMemViewTest, MoveAssignment_ToNull) {

    GlobalMemView destination;
    auto source_mem = GlobalMem::AllocMovableFromString(L"move");
    auto source_handle = source_mem.Handle();
    GlobalMemView source{ source_handle };

    destination = std::move(source);

    ASSERT_FALSE(source);
    ASSERT_EQ(destination->Handle(), source_handle);
    ASSERT_EQ(destination->InterpretAsString(), L"move");
    ASSERT_NE(GlobalFlags(source_handle), GMEM_INVALID_HANDLE);
}


TEST(GlobalMemViewTest, MoveAssignment_NullToNull) {

    GlobalMemView source;
    GlobalMemView destination;
    destination = std::move(source);

    ASSERT_FALSE(source);
    ASSERT_FALSE(destination);
}


TEST(GlobalMemViewTest, MoveAssignment_Self) {

    auto global_mem = GlobalMem::AllocMovableFromString(L"move");
    auto handle = global_mem.Handle();
    GlobalMemView view{ handle };

    view = std::move(view);

    ASSERT_TRUE(view);
    ASSERT_EQ(view->Handle(), handle);
    ASSERT_EQ(view->InterpretAsString(), L"move");
    ASSERT_NE(GlobalFlags(handle), GMEM_INVALID_HANDLE);
}


TEST(GlobalMemViewTest, Access) {

    auto global_mem = GlobalMem::AllocMovableFromString(L"access");
    GlobalMemView view{ global_mem.Handle() };

    ASSERT_EQ(view->Size(), global_mem.Size());
    ASSERT_FALSE(view->IsDiscarded());

    auto lock = view->Lock();
    auto pointer = reinterpret_cast<const wchar_t*>(lock.Pointer());
    ASSERT_EQ(std::wstring(pointer), L"access");
}
