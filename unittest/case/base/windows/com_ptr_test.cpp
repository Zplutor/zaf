#include <gtest/gtest.h>
#include <memory>
#include <zaf/base/windows/com_ptr.h>
#include <zaf/base/non_copyable.h>

namespace {

class BaseObject : public IUnknown, zaf::NonCopyableNonMovable {
public:
    BaseObject() : is_deleted_(std::make_shared<bool>(false)) {

    }

    ~BaseObject() {
        *is_deleted_ = true;
    }

    LONG ReferenceCount() const {
        return reference_count_;
    }

    const std::shared_ptr<bool>& IsDeleted() const {
        return is_deleted_;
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

    HRESULT QueryInterface(REFIID riid, LPVOID* ppvObj) override {

        if (riid == IID_IUnknown) {
            *ppvObj = this;
            AddRef();
            return S_OK;
        }

        return E_NOINTERFACE;
    }

private:
    LONG reference_count_{ 1 };
    std::shared_ptr<bool> is_deleted_;
};


class DerivedObject : public BaseObject {
public:

};

}


TEST(COMPtrTest, TypeAssert) {

    zaf::COMPtr<IUnknown> unknown;
    zaf::COMPtr<BaseObject> ole_object;

    //Compile will fail if uncomment below line.
    //zaf::COMPtr<int> i;
}


TEST(COMPtrTest, Construction) {

    {
        zaf::COMPtr<BaseObject> object(new BaseObject());
        ASSERT_EQ(object.Inner()->ReferenceCount(), 1);
    }

    {
        zaf::COMPtr<BaseObject> object(new DerivedObject());
        ASSERT_EQ(object.Inner()->ReferenceCount(), 1);
        ASSERT_NE(dynamic_cast<DerivedObject*>(object.Inner()), nullptr);
    }

    //Implicit convertible from nullptr.
    {
        zaf::COMPtr<BaseObject> object = nullptr;
    }
}


TEST(COMPtrTest, Destruction) {

    std::shared_ptr<bool> is_deleted;
    {
        zaf::COMPtr<BaseObject> object(new BaseObject());
        is_deleted = object->IsDeleted();
    }
    ASSERT_TRUE(is_deleted);
}


TEST(COMPtrTest, CopyConstruction) {

    //Copy construct from a valid object.
    {
        zaf::COMPtr<BaseObject> object(new BaseObject());
        zaf::COMPtr<BaseObject> copy_object(object);

        ASSERT_TRUE(object);
        ASSERT_EQ(object.Inner(), copy_object.Inner());
        ASSERT_EQ(object.Inner()->ReferenceCount(), 2);
    }

    //Copy construct from an invalid object.
    {
        zaf::COMPtr<BaseObject> object;
        zaf::COMPtr<BaseObject> copy_object(object);

        ASSERT_FALSE(object);
        ASSERT_FALSE(copy_object);
    }

    //Copy construct from valid derived COMPtr.
    {
        zaf::COMPtr<DerivedObject> derived_object(new DerivedObject());
        zaf::COMPtr<BaseObject> base_object(derived_object);
        ASSERT_TRUE(base_object);
        ASSERT_EQ(base_object.Inner(), derived_object.Inner());
        ASSERT_EQ(base_object->ReferenceCount(), 2);
    }

    //Copy construct from invalid derived COMPtr.
    {
        zaf::COMPtr<DerivedObject> derived_object;
        zaf::COMPtr<BaseObject> base_object(derived_object);
        ASSERT_FALSE(derived_object);
        ASSERT_FALSE(base_object);
    }

    //Implicit convert from derived COMPtr.
    {
        auto function1 = [](const zaf::COMPtr<BaseObject>& object) {
            return !!dynamic_cast<DerivedObject*>(object.Inner());
        };

        auto function2 = [](zaf::COMPtr<BaseObject> object) {
            return !!dynamic_cast<DerivedObject*>(object.Inner());
        };

        zaf::COMPtr<DerivedObject> derived_object(new DerivedObject());
        ASSERT_TRUE(function1(derived_object));
        ASSERT_TRUE(function2(derived_object));
    }
}


TEST(COMPtrTest, CopyAssignment) {

    //Copy assign from a valid object.
    {
        zaf::COMPtr<BaseObject> object(new BaseObject());
        zaf::COMPtr<BaseObject> other_object(new BaseObject());
        auto is_deleted = other_object->IsDeleted();
        other_object = object;

        ASSERT_TRUE(*is_deleted);
        ASSERT_TRUE(object);
        ASSERT_EQ(object.Inner(), other_object.Inner());
        ASSERT_EQ(object.Inner()->ReferenceCount(), 2);
    }

    //Copy assign from an invalid object.
    {
        zaf::COMPtr<BaseObject> object;
        zaf::COMPtr<BaseObject> other_object;
        other_object = object;

        ASSERT_FALSE(object);
        ASSERT_FALSE(other_object);
    }

    //Copy assign from valid derived COMPtr.
    {
        zaf::COMPtr<DerivedObject> derived_object(new DerivedObject());
        zaf::COMPtr<BaseObject> base_object(new BaseObject());
        auto is_deleted = base_object->IsDeleted();
        base_object = derived_object;

        ASSERT_TRUE(*is_deleted);
        ASSERT_TRUE(base_object);
        ASSERT_EQ(base_object.Inner(), derived_object.Inner());
        ASSERT_EQ(base_object->ReferenceCount(), 2);
    }

    //Copy assign from invalid derived COMPtr.
    {
        zaf::COMPtr<DerivedObject> derived_object;
        zaf::COMPtr<BaseObject> base_object;
        base_object = derived_object;

        ASSERT_FALSE(derived_object);
        ASSERT_FALSE(base_object);
    }

    //Self copy assignment.
    {
        zaf::COMPtr<BaseObject> object{ new BaseObject() };
        object = object;
        ASSERT_TRUE(object);
        ASSERT_EQ(object->ReferenceCount(), 1);
    }

    //Indirect self copy assignment.
    {
        zaf::COMPtr<DerivedObject> derived_object{ new DerivedObject() };
        zaf::COMPtr<BaseObject> base_object{ derived_object };

        base_object = derived_object;
        ASSERT_TRUE(base_object);
        ASSERT_EQ(base_object->ReferenceCount(), 2);

        ASSERT_TRUE(derived_object);
        ASSERT_EQ(derived_object->ReferenceCount(), 2);
    }
}


TEST(COMPtrTest, MoveConstruction) {

    //Move construct from a valid object.
    {
        zaf::COMPtr<BaseObject> object(new BaseObject());
        auto is_deleted = object->IsDeleted();
        zaf::COMPtr<BaseObject> other_object(std::move(object));

        ASSERT_FALSE(*is_deleted);
        ASSERT_FALSE(object);
        ASSERT_TRUE(other_object);
        ASSERT_EQ(other_object.Inner()->ReferenceCount(), 1);
    }

    //Move construct from an invalid object.
    {
        zaf::COMPtr<BaseObject> object;
        zaf::COMPtr<BaseObject> other_object(std::move(object));

        ASSERT_FALSE(object);
        ASSERT_FALSE(other_object);
    }

    //Move construct from valid derived object.
    {
        zaf::COMPtr<DerivedObject> derived_object(new DerivedObject());
        auto is_deleted = derived_object->IsDeleted();
        zaf::COMPtr<BaseObject> base_object(std::move(derived_object));

        ASSERT_FALSE(*is_deleted);
        ASSERT_FALSE(derived_object);
        ASSERT_TRUE(base_object);
        ASSERT_EQ(base_object.Inner()->ReferenceCount(), 1);
    }

    //Move construct from invalid derived object.
    {
        zaf::COMPtr<DerivedObject> derived_object;
        zaf::COMPtr<BaseObject> base_object(std::move(derived_object));

        ASSERT_FALSE(derived_object);
        ASSERT_FALSE(base_object);
    }
}


TEST(COMPtrTest, MoveAssignment) {

    //Move assign from a valid object.
    {
        zaf::COMPtr<BaseObject> object(new BaseObject());
        zaf::COMPtr<BaseObject> other_object(new BaseObject());
        auto is_deleted = other_object->IsDeleted();
        other_object = std::move(object);

        ASSERT_TRUE(*is_deleted);
        ASSERT_FALSE(object);
        ASSERT_TRUE(other_object);
        ASSERT_EQ(other_object.Inner()->ReferenceCount(), 1);
    }

    //Move assign from an invalid object.
    {
        zaf::COMPtr<BaseObject> object;
        zaf::COMPtr<BaseObject> other_object;
        other_object = std::move(object);

        ASSERT_FALSE(object);
        ASSERT_FALSE(other_object);
    }

    //Move assign from valid derived object.
    {
        zaf::COMPtr<DerivedObject> derived(new DerivedObject());
        zaf::COMPtr<BaseObject> base(new BaseObject());;
        auto is_deleted = base->IsDeleted();
        base = std::move(derived);

        ASSERT_TRUE(*is_deleted);
        ASSERT_FALSE(derived);
        ASSERT_TRUE(base);
        ASSERT_EQ(base->ReferenceCount(), 1);
    }

    //Move assign from invalid derived object.
    {
        zaf::COMPtr<DerivedObject> derived;
        zaf::COMPtr<BaseObject> base;
        base = std::move(derived);

        ASSERT_FALSE(derived);
        ASSERT_FALSE(base);
    }

    //Self move assignment.
    {
        zaf::COMPtr<BaseObject> object{ new BaseObject() };
        object = std::move(object);
        ASSERT_TRUE(object);
        ASSERT_EQ(object->ReferenceCount(), 1);
    }

    //Indirect self move assignment.
    {
        zaf::COMPtr<DerivedObject> derived_object{ new DerivedObject() };
        zaf::COMPtr<BaseObject> base_object{ derived_object };

        base_object = std::move(derived_object);
        ASSERT_TRUE(base_object);
        ASSERT_EQ(base_object->ReferenceCount(), 1);

        ASSERT_FALSE(derived_object);
    }
}


TEST(COMPtrTest, OperatorBool) {

    {
        zaf::COMPtr<BaseObject> object;
        {
            bool has_value{};
            if (object) {
                has_value = true;
            }
            ASSERT_FALSE(has_value);
        }
        {
            bool has_value{ true };
            if (!object) {
                has_value = false;
            }
            ASSERT_FALSE(has_value);
        }
    }

    {
        zaf::COMPtr<BaseObject> object(new BaseObject());
        {
            bool has_value{};
            if (object) {
                has_value = true;
            }
            ASSERT_TRUE(has_value);
        }
        {
            bool has_value{ true };
            if (!object) {
                has_value = false;
            }
            ASSERT_TRUE(has_value);
        }
    }
}


TEST(COMPtrTest, CompareWithNullptr) {

    {
        zaf::COMPtr<BaseObject> object;
        ASSERT_TRUE(object == nullptr);
        ASSERT_TRUE(nullptr == object);
        ASSERT_FALSE(object != nullptr);
        ASSERT_FALSE(nullptr != object);
    }

    {
        zaf::COMPtr<BaseObject> object(new BaseObject());
        ASSERT_FALSE(object == nullptr);
        ASSERT_FALSE(nullptr == object);
        ASSERT_TRUE(object != nullptr);
        ASSERT_TRUE(nullptr != object);
    }
}


TEST(COMPtrTest, CompareTwoPtrs) {

    auto com_ptr1 = zaf::MakeCOMPtr<BaseObject>();
    auto com_ptr2 = zaf::MakeCOMPtr<BaseObject>();
    bool is_less = com_ptr1.Inner() < com_ptr2.Inner();

    // ==
    ASSERT_TRUE(com_ptr1 == com_ptr1);
    ASSERT_FALSE(com_ptr1 == com_ptr2);

    // !=
    ASSERT_FALSE(com_ptr1 != com_ptr1);
    ASSERT_TRUE(com_ptr1 != com_ptr2);

    // <
    ASSERT_FALSE(com_ptr1 < com_ptr1);
    if (is_less) {
        ASSERT_TRUE(com_ptr1 < com_ptr2);
        ASSERT_FALSE(com_ptr2 < com_ptr1);
    }
    else {
        ASSERT_FALSE(com_ptr1 < com_ptr2);
        ASSERT_TRUE(com_ptr2 < com_ptr1);
    }

    // <=
    ASSERT_TRUE(com_ptr1 <= com_ptr1);
    if (is_less) {
        ASSERT_TRUE(com_ptr1 <= com_ptr2);
        ASSERT_FALSE(com_ptr2 <= com_ptr1);
    }
    else {
        ASSERT_FALSE(com_ptr1 <= com_ptr2);
        ASSERT_TRUE(com_ptr2 <= com_ptr1);
    }

    // >
    ASSERT_FALSE(com_ptr1 > com_ptr1);
    if (is_less) {
        ASSERT_FALSE(com_ptr1 > com_ptr2);
        ASSERT_TRUE(com_ptr2 > com_ptr1);
    }
    else {
        ASSERT_TRUE(com_ptr1 > com_ptr2);
        ASSERT_FALSE(com_ptr2 > com_ptr1);
    }

    // >=
    ASSERT_TRUE(com_ptr1 >= com_ptr1);
    if (is_less) {
        ASSERT_FALSE(com_ptr1 >= com_ptr2);
        ASSERT_TRUE(com_ptr2 >= com_ptr1);
    }
    else {
        ASSERT_TRUE(com_ptr1 >= com_ptr2);
        ASSERT_FALSE(com_ptr2 >= com_ptr1);
    }
}


TEST(COMPtrTest, Hash) {

    {
        zaf::COMPtr<BaseObject> null_ptr;
        ASSERT_EQ(
            std::hash<zaf::COMPtr<BaseObject>>()(null_ptr),
            std::hash<BaseObject*>()(nullptr));
    }

    {
        auto com_ptr = zaf::MakeCOMPtr<BaseObject>();
        auto com_ptr_copy = com_ptr;
        ASSERT_EQ(
            std::hash<zaf::COMPtr<BaseObject>>()(com_ptr),
            std::hash<zaf::COMPtr<BaseObject>>()(com_ptr_copy));
        ASSERT_EQ(
            std::hash<zaf::COMPtr<BaseObject>>()(com_ptr),
            std::hash<BaseObject*>()(com_ptr.Inner()));
    }
}


TEST(COMPtrTest, Reset) {

    {
        zaf::COMPtr<BaseObject> object;
        object.Reset();
        ASSERT_FALSE(object);
    }

    {
        zaf::COMPtr<BaseObject> object;
        object.Reset(new BaseObject());
        ASSERT_TRUE(object);
        ASSERT_EQ(object->ReferenceCount(), 1);
    }

    {
        zaf::COMPtr<BaseObject> object{ new BaseObject() };
        auto is_deleted = object->IsDeleted();
        object.Reset();
        ASSERT_FALSE(object);
        ASSERT_TRUE(*is_deleted);
    }

    //Reset to itself.
    {
        zaf::COMPtr<BaseObject> object{ new BaseObject() };
        object.Reset(object.Inner());

        ASSERT_TRUE(object);
        ASSERT_EQ(object->ReferenceCount(), 1);
    }
}


TEST(COMPtrTest, ResetAsVoid) {

    zaf::COMPtr<BaseObject> object(new BaseObject());

    zaf::COMPtr<IUnknown> unknown;
    HRESULT hresult = object->QueryInterface(IID_IUnknown, unknown.ResetAsVoid());

    ASSERT_EQ(hresult, S_OK);
    ASSERT_TRUE(unknown);
    ASSERT_EQ(object.Inner(), unknown.Inner());
    ASSERT_EQ(object->ReferenceCount(), 2);
}


TEST(COMObjecTest, OperatorArrow) {

    zaf::COMPtr<BaseObject> object(new BaseObject());
    ASSERT_EQ(object->ReferenceCount(), 1);
}


TEST(COMPtrTest, TryQuery) {

    zaf::COMPtr<BaseObject> object(new BaseObject());

    {
        auto unknown = object.TryQuery<IUnknown>();
        ASSERT_TRUE(unknown);
        ASSERT_EQ(object.Inner(), unknown.Inner());

        auto ole_object = object.TryQuery<IOleObject>();
        ASSERT_FALSE(ole_object);
    }

    {
        auto unknown = object.TryQuery<IUnknown>(IID_IUnknown);
        ASSERT_TRUE(unknown);
        ASSERT_EQ(object.Inner(), unknown.Inner());

        auto ole_object = object.TryQuery<IOleObject>(IID_IOleObject);
        ASSERT_FALSE(ole_object);
    }
}


TEST(COMPtrTest, Query) {

    zaf::COMPtr<BaseObject> object(new BaseObject());

    {
        auto unknown = object.Query<IUnknown>();
        ASSERT_TRUE(unknown);
        ASSERT_EQ(object.Inner(), unknown.Inner());

        ASSERT_THROW(object.Query<IOleObject>(), zaf::COMError);
    }

    {
        auto unknown = object.Query<IUnknown>(IID_IUnknown);
        ASSERT_TRUE(unknown);
        ASSERT_EQ(object.Inner(), unknown.Inner());

        ASSERT_THROW(object.Query<IOleObject>(IID_IOleObject), zaf::COMError);
    }
}


TEST(COMPtrTest, AdoptCOMPtr) {

    {
        auto com_ptr = zaf::AdoptCOMPtr<BaseObject>(nullptr);
        ASSERT_FALSE(com_ptr);
    }

    {
        auto ptr = new BaseObject();
        auto com_ptr = zaf::AdoptCOMPtr(ptr);
        ASSERT_EQ(com_ptr->ReferenceCount(), 1);
    }
}


TEST(COMPtrTest, RetainCOMPtr) {

    {
        auto com_ptr = zaf::RetainCOMPtr<BaseObject>(nullptr);
        ASSERT_FALSE(com_ptr);
    }

    {
        auto ptr = new BaseObject();
        auto com_ptr = zaf::RetainCOMPtr(ptr);
        ASSERT_EQ(com_ptr->ReferenceCount(), 2);
        ptr->Release();
    }
}


TEST(COMPtrTest, Hash) {

    auto com_ptr1 = zaf::MakeCOMPtr<BaseObject>();
    auto com_ptr2 = com_ptr1;

    ASSERT_EQ(
        std::hash<zaf::COMPtr<BaseObject>>()(com_ptr1),
        std::hash<BaseObject*>()(com_ptr1.Inner()));

    ASSERT_EQ(
        std::hash<zaf::COMPtr<BaseObject>>()(com_ptr1),
        std::hash<zaf::COMPtr<BaseObject>>()(com_ptr2));
}


TEST(COMPtrTest, UseInMap) {

    auto com_ptr1 = zaf::MakeCOMPtr<BaseObject>();
    auto com_ptr2 = zaf::MakeCOMPtr<BaseObject>();

    std::map<zaf::COMPtr<BaseObject>, int> map;
    map[com_ptr1] = 10;
    map[com_ptr2] = 20;
    ASSERT_EQ(map.size(), 2);

    auto iterator1 = map.find(com_ptr1);
    ASSERT_NE(iterator1, map.end());
    ASSERT_EQ(iterator1->second, 10);

    auto iterator2 = map.find(com_ptr2);
    ASSERT_NE(iterator2, map.end());
    ASSERT_EQ(iterator2->second, 20);
}


TEST(COMPtrTest, UseInUnorderedMap) {

    auto com_ptr1 = zaf::MakeCOMPtr<BaseObject>();
    auto com_ptr2 = zaf::MakeCOMPtr<BaseObject>();
    std::unordered_map<zaf::COMPtr<BaseObject>, int> map;

    map[com_ptr1] = 10;
    map[com_ptr2] = 20;
    ASSERT_EQ(map.size(), 2);

    auto iterator1 = map.find(com_ptr1);
    ASSERT_NE(iterator1, map.end());
    ASSERT_EQ(iterator1->second, 10);

    auto iterator2 = map.find(com_ptr2);
    ASSERT_NE(iterator2, map.end());
    ASSERT_EQ(iterator2->second, 20);
}