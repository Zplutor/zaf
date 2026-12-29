#pragma once

#include <oleidl.h>
#include <zaf/base/windows/com/com_ptr.h>
#include <zaf/base/windows/com/data_transfer/internal/immutable_data_object.h>

namespace zaf::internal {

class ImmutableDataFormatEnumerator : public IEnumFORMATETC {
public:
    explicit ImmutableDataFormatEnumerator(COMPtr<ImmutableDataObject> data_object) noexcept;

    //IUnknown interfaces
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, LPVOID* ppvObj) override;
    ULONG STDMETHODCALLTYPE AddRef() override;
    ULONG STDMETHODCALLTYPE Release() override;

    //IEnumFORMATETC interfaces
    HRESULT STDMETHODCALLTYPE Next(ULONG celt, FORMATETC* rgelt, ULONG* pceltFetched) override;
    HRESULT STDMETHODCALLTYPE Skip(ULONG celt) override;
    HRESULT STDMETHODCALLTYPE Reset(void) override;
    HRESULT STDMETHODCALLTYPE Clone(IEnumFORMATETC** ppenum) override;

private:
    LONG reference_count_{ 1 };
    std::size_t current_index_{};
    COMPtr<ImmutableDataObject> data_object_;
};

}