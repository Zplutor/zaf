#include <zaf/base/windows/com/data_transfer/storage_medium_type.h>

namespace zaf {

StorageMediumTypeSet::StorageMediumTypeSet(DWORD value) noexcept : value_(value) {

}


zaf::StorageMediumTypeSet::StorageMediumTypeSet(
    std::initializer_list<StorageMediumType> types) noexcept {

    for (auto type : types) {
        Add(type);
    }
}


void StorageMediumTypeSet::Add(StorageMediumType type) noexcept {
    value_ |= static_cast<DWORD>(type);
}


void StorageMediumTypeSet::Remove(StorageMediumType type) noexcept {
    value_ &= ~static_cast<DWORD>(type);
}


bool StorageMediumTypeSet::Contains(StorageMediumType type) const noexcept {
    return (value_ & static_cast<DWORD>(type)) != 0;
}


bool StorageMediumTypeSet::Intersects(StorageMediumTypeSet other) const noexcept {
    return (value_ & other.value_) != 0;
}


StorageMediumTypeSet::operator DWORD() const noexcept {
    return value_;
}

}