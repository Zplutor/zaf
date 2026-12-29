#pragma once

#include <oleidl.h>
#include <zaf/base/windows/com/data_transfer/internal/transferable_data_list.h>

namespace zaf::internal {

class ImmutableDataObject : public IDataObject {
public:
    explicit ImmutableDataObject(TransferableDataList data_list) noexcept;

    //IUnknown interfaces
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, LPVOID* ppvObj) override;
    ULONG STDMETHODCALLTYPE AddRef() override;
    ULONG STDMETHODCALLTYPE Release() override;

    //IDataObject interfaces
    HRESULT STDMETHODCALLTYPE GetData(FORMATETC* pformatetcIn, STGMEDIUM* pmedium) override;
    HRESULT STDMETHODCALLTYPE GetDataHere(FORMATETC* pformatetc, STGMEDIUM* pmedium) override;
    HRESULT STDMETHODCALLTYPE QueryGetData(FORMATETC* pformatetc) override;
    HRESULT STDMETHODCALLTYPE GetCanonicalFormatEtc(
        FORMATETC* pformatectIn, 
        FORMATETC* pformatetcOut) override;
    HRESULT STDMETHODCALLTYPE SetData(
        FORMATETC* pformatetc,
        STGMEDIUM* pmedium,
        BOOL fRelease) override;
    HRESULT STDMETHODCALLTYPE EnumFormatEtc(
        DWORD dwDirection, 
        IEnumFORMATETC** ppenumFormatEtc) override;
    HRESULT STDMETHODCALLTYPE DAdvise(
        FORMATETC* pformatetc,
        DWORD advf,
        IAdviseSink* pAdvSink,
        DWORD* pdwConnection) override;
    HRESULT STDMETHODCALLTYPE  DUnadvise(DWORD dwConnection) override;
    HRESULT STDMETHODCALLTYPE  EnumDAdvise(IEnumSTATDATA** ppenumAdvise) override;

    const TransferableDataList& DataList() const noexcept {
        return data_list_;
    }

private:
    LONG reference_count_{ 1 };
    const TransferableDataList data_list_;
};

}
