#include <zaf/base/windows/com/data_transfer/storage_medium.h>
#include <zaf/base/error/precondition_error.h>
#include <zaf/base/windows/com/data_transfer/internal/medium_wrapping.h>

namespace zaf {

StorageMedium StorageMedium::FromString(std::wstring_view string) {
    return FromGlobalMem(GlobalMem::AllocMovableFromString(string));
}


StorageMedium StorageMedium::FromGlobalMem(GlobalMem global_mem) {
    STGMEDIUM inner{};
    inner.tymed = TYMED_HGLOBAL;
    inner.hGlobal = global_mem.Detach();
    return StorageMedium{ inner };
}


StorageMedium::StorageMedium(const STGMEDIUM& inner) : inner_(internal::WrapSTGMEDIUM(inner)) {

}


StorageMedium::~StorageMedium() {
    Reset();
}


StorageMedium::StorageMedium(const StorageMedium& other) : inner_(internal::ShallowCopySTGMEDIUM(other.inner_)) {

}


StorageMedium& StorageMedium::operator=(const StorageMedium& other) {
    if (this != &other) {
        Reset(internal::ShallowCopySTGMEDIUM(other.inner_));
    }
    return *this;
}


StorageMedium::StorageMedium(StorageMedium&& other) : inner_(other.Detach()) {

}


StorageMedium& StorageMedium::operator=(StorageMedium&& other) {
    if (this != &other) {
        Reset(other.Detach());
    }
    return *this;
}


void StorageMedium::Reset(const STGMEDIUM& new_inner) {
    ReleaseStgMedium(&inner_);
    inner_ = internal::WrapSTGMEDIUM(new_inner);
}


STGMEDIUM StorageMedium::Detach() {

    auto result = inner_;
    inner_ = {};
    return result;
}


void StorageMedium::VisitGlobalMem(const std::function<void(const GlobalMem&)>& visitor) const {

    ZAF_EXPECT(Type() == StorageMediumType::GlobalMem);

    GlobalMem global_mem{ inner_.hGlobal };
    try {
        visitor(global_mem);
        auto handle = global_mem.Detach();
    }
    catch (...) {
        auto handle = global_mem.Detach();
        throw;
    }
}


std::wstring StorageMedium::ToString() const {

    std::wstring result;
    VisitGlobalMem([&result](const GlobalMem& global_mem) {
        result = global_mem.InterpretAsString();
    });
    return result;
}

}