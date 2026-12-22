#include <gtest/gtest.h>
#include <zaf/base/as.h>
#include <zaf/base/error/precondition_error.h>
#include <zaf/base/windows/global_mem.h>
#include <zaf/base/windows/com/data_transfer/internal/medium_wrapper.h>
#include <zaf/base/windows/com/data_transfer/storage_medium.h>

using namespace zaf;

namespace {

class Releaser : public IUnknown {
public:
    ~Releaser() {
        *is_deleted_ = true;
    }

    const std::shared_ptr<bool>& IsDeleted() const {
        return is_deleted_;
    }

    LONG ReferenceCount() const {
        return reference_count_;
    }

    HRESULT QueryInterface(REFIID riid, LPVOID* ppvObj) override {

        if (!ppvObj) {
            return E_INVALIDARG;
        }

        if (riid == IID_IUnknown) {
            *ppvObj = this;
            AddRef();
            return S_OK;
        }

        *ppvObj = nullptr;
        return E_NOINTERFACE;
    }


    ULONG AddRef() override {
        return InterlockedIncrement(&reference_count_);
    }


    ULONG Release() override {
        ULONG result = InterlockedDecrement(&reference_count_);
        if (result == 0) {
            delete this;
        }
        return result;
    }

private:
    LONG reference_count_{ 1 };
    std::shared_ptr<bool> is_deleted_{ std::make_shared<bool>() };
};


STGMEDIUM CreateGlobalMemSTGMEDIUM() {

    STGMEDIUM result{};
    result.tymed = TYMED_HGLOBAL;
    auto global_mem = GlobalMem::AllocMovable(10);
    result.hGlobal = global_mem.Detach();
    return result;
}

}

static_assert(!std::is_copy_constructible_v<StorageMedium>);
static_assert(!std::is_copy_assignable_v<StorageMedium>);
static_assert(std::is_move_constructible_v<StorageMedium>);
static_assert(std::is_move_assignable_v<StorageMedium>);


TEST(StorageMediumTest, FromGlobalMem_Precondition) {
    ASSERT_THROW(StorageMedium::FromGlobalMem({}), PreconditionError);
}


TEST(StorageMediumTest, FromGlobalMem) {

    auto global_mem = GlobalMem::AllocMovableFromString(L"globalmem");
    auto medium = StorageMedium::FromGlobalMem(std::move(global_mem));
    ASSERT_EQ(medium.Type(), StorageMediumType::GlobalMem);
}


TEST(StorageMediumTest, DefaultConstruct) {
    StorageMedium medium;
    ASSERT_EQ(medium.Type(), StorageMediumType::Null);
}


TEST(StorageMediumTest, ConstructWithSTDMEDIUM) {
    
    //Global memory without releaser.
    {
        auto inner = CreateGlobalMemSTGMEDIUM();
        StorageMedium medium{ inner };
        ASSERT_EQ(medium.Type(), StorageMediumType::GlobalMem);
        ASSERT_EQ(medium.Inner().pUnkForRelease, nullptr);
    }

    //Global memory with releaser.
    {
        auto inner = CreateGlobalMemSTGMEDIUM();
        inner.pUnkForRelease = new Releaser();

        StorageMedium medium{ inner };
        ASSERT_EQ(medium.Type(), StorageMediumType::GlobalMem);
        ASSERT_NE(medium.Inner().pUnkForRelease, nullptr);

        auto releaser = As<Releaser>(medium.Inner().pUnkForRelease);
        ASSERT_NE(releaser, nullptr);
        ASSERT_EQ(releaser->ReferenceCount(), 1);
    }
}


TEST(StorageMediumTest, Destruct) {

    //Destruct without releaser
    {
        auto inner = CreateGlobalMemSTGMEDIUM();
        auto global_handle = inner.hGlobal;
        {
            StorageMedium medium{ inner };
        }
        auto free_result = GlobalFree(global_handle);
        //Failure is expected. The result is equal to the passed in handle if failed.
        ASSERT_EQ(free_result, global_handle);
    }

    //Destruct with releaser.
    {
        auto releaser = new Releaser();
        auto is_deleted = releaser->IsDeleted();

        auto inner = CreateGlobalMemSTGMEDIUM();
        inner.pUnkForRelease = releaser;
        {
            StorageMedium medium{ inner };
        }
        ASSERT_EQ(*is_deleted, true);
    }
}


TEST(StorageMediumTest, MoveConstructor) {

    auto inner = CreateGlobalMemSTGMEDIUM();
    auto global_handle = inner.hGlobal;

    StorageMedium source{ inner };
    StorageMedium destination{ std::move(source) };

    ASSERT_EQ(source.Type(), StorageMediumType::Null);
    ASSERT_EQ(source.Inner().tymed, TYMED_NULL);
    ASSERT_EQ(source.Inner().hGlobal, nullptr);
    ASSERT_EQ(source.Inner().pUnkForRelease, nullptr);

    ASSERT_EQ(destination.Type(), StorageMediumType::GlobalMem);
    ASSERT_EQ(destination.Inner().tymed, TYMED_HGLOBAL);
    ASSERT_EQ(destination.Inner().hGlobal, global_handle);
    ASSERT_EQ(destination.Inner().pUnkForRelease, nullptr);
    ASSERT_NE(GlobalFlags(global_handle), GMEM_INVALID_HANDLE);
}


TEST(StorageMediumTest, MoveConstructor_WithReleaser) {

    auto releaser = new Releaser();
    auto is_deleted = releaser->IsDeleted();

    auto inner = CreateGlobalMemSTGMEDIUM();
    inner.pUnkForRelease = releaser;

    StorageMedium source{ inner };
    {
        StorageMedium destination{ std::move(source) };

        ASSERT_FALSE(*is_deleted);
        ASSERT_EQ(source.Type(), StorageMediumType::Null);
        ASSERT_EQ(destination.Type(), StorageMediumType::GlobalMem);
        ASSERT_EQ(destination.Inner().pUnkForRelease, releaser);
        ASSERT_EQ(releaser->ReferenceCount(), 1);
    }
    ASSERT_TRUE(*is_deleted);
}


TEST(StorageMediumTest, MoveConstructor_Empty) {

    StorageMedium source;
    StorageMedium destination{ std::move(source) };

    ASSERT_EQ(source.Type(), StorageMediumType::Null);
    ASSERT_EQ(destination.Type(), StorageMediumType::Null);
}


TEST(StorageMediumTest, MoveAssignment) {

    auto source_inner = CreateGlobalMemSTGMEDIUM();
    auto source_handle = source_inner.hGlobal;
    StorageMedium source{ source_inner };

    auto destination_inner = CreateGlobalMemSTGMEDIUM();
    auto destination_handle = destination_inner.hGlobal;
    StorageMedium destination{ destination_inner };

    StorageMedium& result = (destination = std::move(source));
    ASSERT_EQ(&result, &destination);

    ASSERT_EQ(source.Type(), StorageMediumType::Null);
    ASSERT_EQ(source.Inner().hGlobal, nullptr);

    ASSERT_EQ(destination.Type(), StorageMediumType::GlobalMem);
    ASSERT_EQ(destination.Inner().hGlobal, source_handle);
    ASSERT_EQ(GlobalFlags(destination_handle), GMEM_INVALID_HANDLE);
    ASSERT_NE(GlobalFlags(source_handle), GMEM_INVALID_HANDLE);
}


TEST(StorageMediumTest, MoveAssignment_FromEmpty) {

    auto destination_inner = CreateGlobalMemSTGMEDIUM();
    auto destination_handle = destination_inner.hGlobal;
    StorageMedium destination{ destination_inner };

    StorageMedium source;
    destination = std::move(source);

    ASSERT_EQ(source.Type(), StorageMediumType::Null);
    ASSERT_EQ(destination.Type(), StorageMediumType::Null);
    ASSERT_EQ(GlobalFlags(destination_handle), GMEM_INVALID_HANDLE);
}


TEST(StorageMediumTest, MoveAssignment_ToEmpty) {

    StorageMedium destination;

    auto source_inner = CreateGlobalMemSTGMEDIUM();
    auto source_handle = source_inner.hGlobal;
    StorageMedium source{ source_inner };

    destination = std::move(source);

    ASSERT_EQ(source.Type(), StorageMediumType::Null);
    ASSERT_EQ(destination.Type(), StorageMediumType::GlobalMem);
    ASSERT_EQ(destination.Inner().hGlobal, source_handle);
}


TEST(StorageMediumTest, MoveAssignment_EmptyToEmpty) {

    StorageMedium source;
    StorageMedium destination;
    destination = std::move(source);

    ASSERT_EQ(source.Type(), StorageMediumType::Null);
    ASSERT_EQ(destination.Type(), StorageMediumType::Null);
}


TEST(StorageMediumTest, MoveAssignment_Self) {

    auto inner = CreateGlobalMemSTGMEDIUM();
    auto global_handle = inner.hGlobal;
    StorageMedium medium{ inner };

    medium = std::move(medium);

    ASSERT_EQ(medium.Type(), StorageMediumType::GlobalMem);
    ASSERT_EQ(medium.Inner().hGlobal, global_handle);
    ASSERT_NE(GlobalFlags(global_handle), GMEM_INVALID_HANDLE);
}


TEST(StorageMediumTest, MoveAssignment_WithReleaser) {

    auto destination_releaser = new Releaser();
    auto destination_is_deleted = destination_releaser->IsDeleted();

    auto destination_inner = CreateGlobalMemSTGMEDIUM();
    destination_inner.pUnkForRelease = destination_releaser;
    StorageMedium destination{ destination_inner };

    auto source_releaser = new Releaser();
    auto source_is_deleted = source_releaser->IsDeleted();

    auto source_inner = CreateGlobalMemSTGMEDIUM();
    source_inner.pUnkForRelease = source_releaser;
    StorageMedium source{ source_inner };

    destination = std::move(source);

    ASSERT_TRUE(*destination_is_deleted);
    ASSERT_FALSE(*source_is_deleted);
    ASSERT_EQ(source.Type(), StorageMediumType::Null);
    ASSERT_EQ(destination.Inner().pUnkForRelease, source_releaser);
    ASSERT_EQ(source_releaser->ReferenceCount(), 1);
}


TEST(StorageMediumTest, Reset) {

    auto inner = CreateGlobalMemSTGMEDIUM();
    auto global_handle = inner.hGlobal;
    StorageMedium medium{ inner };

    medium.Reset();

    ASSERT_EQ(medium.Type(), StorageMediumType::Null);
    ASSERT_EQ(medium.Inner().tymed, TYMED_NULL);
    ASSERT_EQ(medium.Inner().hGlobal, nullptr);
    ASSERT_EQ(medium.Inner().pUnkForRelease, nullptr);
    ASSERT_EQ(GlobalFlags(global_handle), GMEM_INVALID_HANDLE);
}


TEST(StorageMediumTest, Reset_ToNewMedium) {

    auto old_inner = CreateGlobalMemSTGMEDIUM();
    auto old_handle = old_inner.hGlobal;
    StorageMedium medium{ old_inner };

    auto new_inner = CreateGlobalMemSTGMEDIUM();
    auto new_handle = new_inner.hGlobal;
    medium.Reset(new_inner);

    ASSERT_EQ(medium.Type(), StorageMediumType::GlobalMem);
    ASSERT_EQ(medium.Inner().hGlobal, new_handle);
    ASSERT_EQ(GlobalFlags(old_handle), GMEM_INVALID_HANDLE);
    ASSERT_NE(GlobalFlags(new_handle), GMEM_INVALID_HANDLE);
}


TEST(StorageMediumTest, Reset_WithReleaser) {

    auto releaser = new Releaser();
    auto is_deleted = releaser->IsDeleted();

    auto inner = CreateGlobalMemSTGMEDIUM();
    inner.pUnkForRelease = releaser;
    StorageMedium medium{ inner };

    medium.Reset();

    ASSERT_TRUE(*is_deleted);
    ASSERT_EQ(medium.Type(), StorageMediumType::Null);
}


TEST(StorageMediumTest, Reset_Empty) {

    StorageMedium medium;
    medium.Reset();
    ASSERT_EQ(medium.Type(), StorageMediumType::Null);
}


TEST(StorageMediumTest, Detach) {

    auto inner = CreateGlobalMemSTGMEDIUM();
    auto global_handle = inner.hGlobal;

    STGMEDIUM detached{};
    {
        StorageMedium medium{ inner };
        detached = medium.Detach();

        ASSERT_EQ(medium.Type(), StorageMediumType::Null);
        ASSERT_EQ(medium.Inner().tymed, TYMED_NULL);
        ASSERT_EQ(medium.Inner().hGlobal, nullptr);
        ASSERT_EQ(medium.Inner().pUnkForRelease, nullptr);

        ASSERT_EQ(detached.tymed, TYMED_HGLOBAL);
        ASSERT_EQ(detached.hGlobal, global_handle);
        ASSERT_EQ(detached.pUnkForRelease, nullptr);
    }

    ASSERT_NE(GlobalFlags(global_handle), GMEM_INVALID_HANDLE);
    ReleaseStgMedium(&detached);
    ASSERT_EQ(GlobalFlags(global_handle), GMEM_INVALID_HANDLE);
}


TEST(StorageMediumTest, Detach_WithReleaser) {

    auto releaser = new Releaser();
    auto is_deleted = releaser->IsDeleted();

    auto inner = CreateGlobalMemSTGMEDIUM();
    inner.pUnkForRelease = releaser;

    STGMEDIUM detached{};
    {
        StorageMedium medium{ inner };
        detached = medium.Detach();

        ASSERT_FALSE(*is_deleted);
        ASSERT_EQ(medium.Type(), StorageMediumType::Null);
        ASSERT_EQ(detached.pUnkForRelease, releaser);
        ASSERT_EQ(releaser->ReferenceCount(), 1);
    }

    ASSERT_FALSE(*is_deleted);
    ReleaseStgMedium(&detached);
    ASSERT_TRUE(*is_deleted);
}


TEST(StorageMediumTest, Detach_Empty) {

    StorageMedium medium;
    auto detached = medium.Detach();

    ASSERT_EQ(medium.Type(), StorageMediumType::Null);
    ASSERT_EQ(detached.tymed, TYMED_NULL);
    ASSERT_EQ(detached.hGlobal, nullptr);
    ASSERT_EQ(detached.pUnkForRelease, nullptr);

    ReleaseStgMedium(&detached);
}


TEST(StorageMediumTest, AsGlobalMem) {

    auto global_mem = GlobalMem::AllocMovableFromString(L"AsGlobalMem");
    auto handle = global_mem.Handle();
    auto medium = StorageMedium::FromGlobalMem(std::move(global_mem));

    {
        auto view = medium.AsGlobalMem();
        ASSERT_TRUE(view);
        ASSERT_EQ(view->Handle(), handle);
        ASSERT_EQ(view->InterpretAsString(), L"AsGlobalMem");
    }

    ASSERT_EQ(medium.Type(), StorageMediumType::GlobalMem);
    ASSERT_EQ(medium.Inner().hGlobal, handle);
    ASSERT_NE(GlobalFlags(handle), GMEM_INVALID_HANDLE);

    auto view = medium.AsGlobalMem();
    ASSERT_EQ(view->InterpretAsString(), L"AsGlobalMem");
}


TEST(StorageMediumTest, AsGlobalMem_Empty) {

    StorageMedium medium;
    auto view = medium.AsGlobalMem();
    ASSERT_FALSE(view);
    ASSERT_EQ(view->Handle(), nullptr);
}


TEST(StorageMediumTest, AsGlobalMem_File) {

    STGMEDIUM inner{};
    inner.tymed = TYMED_FILE;

    StorageMedium medium{ inner };
    auto view = medium.AsGlobalMem();
    ASSERT_FALSE(view);
    ASSERT_EQ(medium.Type(), StorageMediumType::File);
}


TEST(StorageMediumTest, AsGlobalMem_NullHandle) {

    STGMEDIUM inner{};
    inner.tymed = TYMED_HGLOBAL;
    inner.hGlobal = nullptr;

    StorageMedium medium{ inner };
    ASSERT_EQ(medium.Type(), StorageMediumType::GlobalMem);

    auto view = medium.AsGlobalMem();
    ASSERT_FALSE(view);
    ASSERT_EQ(view->Handle(), nullptr);
}


/*
This test case is not for testing the StorageMedium class. It is for testing the behavior of 
ReleaseStgMedium() function, making sure that the memory of lpszFileName field of STGMEDIUM is 
managed by CoTaskMemAlloc()/CoTaskMemFree().
*/
TEST(StorageMediumTest, STGMEDIUM_ReleaseFile) {

    constexpr const wchar_t* TestString = L"ReleaseFile";

    STGMEDIUM medium{};
    medium.tymed = TYMED_FILE;

    auto string_length = std::wcslen(TestString) + 1;
    medium.lpszFileName =
        reinterpret_cast<LPOLESTR>(CoTaskMemAlloc(string_length * sizeof(wchar_t)));
    wcscpy_s(medium.lpszFileName, string_length, TestString);

    //ReleaseStgMedium() uses CoTaskMemFree() to free the memory of lpszFileName.
    //If we use a mismatched function to allocate memory for lpszFileName, an error would occur.
    ReleaseStgMedium(&medium);
}
