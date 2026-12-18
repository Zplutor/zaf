#include <zaf/base/windows/com/data_transfer/data_descriptor_enumerator.h>
#include <zaf/base/error/precondition_error.h>
#include <zaf/base/windows/com/com_error.h>

namespace zaf {

DataDescriptorEnumerator::DataDescriptorEnumerator(COMPtr<IEnumFORMATETC> ptr) noexcept : 
    ptr_(std::move(ptr)) {

}


std::optional<DataDescriptor> DataDescriptorEnumerator::Next() {

    FORMATETC inner{};
    HRESULT hresult = Ptr()->Next(1, &inner, nullptr);
    ZAF_THROW_IF_COM_ERROR(hresult);

    if (hresult == S_OK) {
        return DataDescriptor{ inner };
    }
    return std::nullopt;
}


void DataDescriptorEnumerator::Reset() {

    HRESULT hresult = Ptr()->Reset();
    ZAF_THROW_IF_COM_ERROR(hresult);
}

}