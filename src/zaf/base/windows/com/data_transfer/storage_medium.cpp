#include <zaf/base/windows/com/data_transfer/storage_medium.h>
#include <zaf/base/error/invalid_data_error.h>
#include <zaf/base/error/precondition_error.h>

namespace zaf {

StorageMedium StorageMedium::FromGlobalMem(GlobalMem global_mem) {

    ZAF_EXPECT(global_mem);

    STGMEDIUM inner{};
    inner.tymed = TYMED_HGLOBAL;
    inner.hGlobal = global_mem.Detach();
    return StorageMedium{ inner };
}


StorageMedium::StorageMedium(const STGMEDIUM& inner) noexcept : inner_(inner) {

}


StorageMedium::~StorageMedium() {
    Reset();
}


StorageMedium::StorageMedium(StorageMedium&& other) noexcept : inner_(other.Detach()) {

}


StorageMedium& StorageMedium::operator=(StorageMedium&& other) noexcept {
    if (this != &other) {
        Reset(other.Detach());
    }
    return *this;
}


void StorageMedium::Reset(const STGMEDIUM& new_inner) noexcept {
    ReleaseStgMedium(&inner_);
    inner_ = new_inner;
}


STGMEDIUM StorageMedium::Detach() noexcept {
    auto result = inner_;
    inner_ = {};
    return result;
}


const STGMEDIUM& StorageMedium::Inner() const noexcept {
    return inner_;
}


StorageMediumType StorageMedium::Type() const noexcept {
    return static_cast<StorageMediumType>(inner_.tymed);
}


GlobalMemView StorageMedium::AsGlobalMem() const noexcept {

    if (Type() == StorageMediumType::GlobalMem) {
        // Prevent an ill-formed STGMEDIUM that has TYMED_HGLOBAL but hGlobal is null.
        if (inner_.hGlobal) {
            return GlobalMemView{ inner_.hGlobal };
        }
    }
    return {};
}

}