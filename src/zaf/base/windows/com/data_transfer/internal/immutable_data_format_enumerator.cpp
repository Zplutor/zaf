#include <zaf/base/windows/com/data_transfer/internal/immutable_data_format_enumerator.h>
#include <zaf/base/windows/com/data_transfer/internal/immutable_data_object.h>

namespace zaf::internal {

ImmutableDataFormatEnumerator::ImmutableDataFormatEnumerator(
    COMPtr<ImmutableDataObject> data_object) noexcept 
    :
    data_object_(std::move(data_object)) {

}


HRESULT ImmutableDataFormatEnumerator::QueryInterface(REFIID riid, LPVOID* ppvObj) {

    if (!ppvObj) {
        return E_INVALIDARG;
    }

    if (riid == IID_IUnknown || riid == IID_IEnumFORMATETC) {
        *ppvObj = this;
        AddRef();
        return S_OK;
    }

    *ppvObj = nullptr;
    return E_NOINTERFACE;
}


ULONG ImmutableDataFormatEnumerator::AddRef() {
    return InterlockedIncrement(&reference_count_);
}


ULONG ImmutableDataFormatEnumerator::Release() {
    ULONG result = InterlockedDecrement(&reference_count_);
    if (result == 0) {
        delete this;
    }
    return result;
}


HRESULT ImmutableDataFormatEnumerator::Next(ULONG celt, FORMATETC* rgelt, ULONG* pceltFetched) {

    if (!rgelt) {
        return E_INVALIDARG;
    }

    if ((celt > 1) && !pceltFetched) {
        return E_INVALIDARG;
    }

    const auto& data_list = data_object_->DataList();
    if (current_index_ >= data_list.size()) {
        return S_FALSE;
    }

    ULONG out_index{};

    auto end_index = (std::min)(current_index_ + celt, data_list.size());
    for (; current_index_ < end_index; ++current_index_) {

        rgelt[out_index] = data_list[current_index_].first.Inner();
        ++out_index;
    }

    if (pceltFetched) {
        *pceltFetched = out_index;
    }
    return S_OK;
}


HRESULT ImmutableDataFormatEnumerator::Skip(ULONG celt) {

    auto new_index = current_index_ + celt;
    if (new_index > data_object_->DataList().size()) {
        return S_FALSE;
    }

    current_index_ = new_index;
    return S_OK;
}


HRESULT ImmutableDataFormatEnumerator::Reset(void) {
    current_index_ = 0;
    return S_OK;
}


HRESULT ImmutableDataFormatEnumerator::Clone(IEnumFORMATETC** ppenum) {
    
    if (!ppenum) {
        return E_INVALIDARG;
    }

    auto new_enumerator = new(std::nothrow) ImmutableDataFormatEnumerator{ data_object_ };
    if (!new_enumerator) {
        return E_OUTOFMEMORY;
    }

    new_enumerator->current_index_ = current_index_;
    *ppenum = new_enumerator;
    return S_OK;
}

}