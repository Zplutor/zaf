#include <zaf/base/windows/com/data_transfer/internal/immutable_data_object.h>
#include <zaf/base/windows/com/data_transfer/internal/immutable_data_format_enumerator.h>
#include <zaf/base/windows/win32_error.h>

namespace zaf::internal {
namespace {

HRESULT WriteDataToMedium(
    const FormatEtc& format_etc,
    const TransferableData& data, 
    STGMEDIUM* pmedium) {

    try {
        auto medium = data.WriteToMedium(format_etc);
        *pmedium = medium.Detach();
        return S_OK;
    }
    catch (const std::bad_alloc&) {
        return E_OUTOFMEMORY;
    }
    catch (const zaf::Win32Error& win32_error) {
        return HRESULT_FROM_WIN32(win32_error.code().value());
    }
    catch (const zaf::COMError& com_error) {
        return com_error.code().value();
    }
    catch (...) {
        return E_UNEXPECTED;
    }
} 

} // namespace  

ImmutableDataObject::ImmutableDataObject(TransferableDataList data_list) noexcept :
    data_list_(std::move(data_list)) {

}


HRESULT ImmutableDataObject::QueryInterface(REFIID riid, LPVOID* ppvObj) {

    if (!ppvObj) {
        return E_INVALIDARG;
    }

    if (riid == IID_IUnknown || riid == IID_IDataObject) {
        *ppvObj = this;
        AddRef();
        return S_OK;
    }

    *ppvObj = nullptr;
    return E_NOINTERFACE;
}


ULONG ImmutableDataObject::AddRef() {
    return InterlockedIncrement(&reference_count_);
}


ULONG ImmutableDataObject::Release() {
    ULONG result = InterlockedDecrement(&reference_count_);
    if (result == 0) {
        delete this;
    }
    return result;
}


HRESULT ImmutableDataObject::GetData(FORMATETC* pformatetcIn, STGMEDIUM* pmedium) {

    if (!pformatetcIn || !pmedium) {
        return E_INVALIDARG;
    }

    for (const auto& [format_etc, data] : data_list_) {

        if (format_etc.IsCompatibleWith(*pformatetcIn)) {
            return WriteDataToMedium(FormatEtc{ *pformatetcIn }, *data, pmedium);
        }
    }

    return DV_E_FORMATETC;
}


HRESULT ImmutableDataObject::GetDataHere(FORMATETC* pformatetc, STGMEDIUM* pmedium) {
    return E_NOTIMPL;
}


HRESULT ImmutableDataObject::QueryGetData(FORMATETC* pformatetc) {
    
    if (!pformatetc) {
        return E_INVALIDARG;
    }

    for (const auto& [format_etc, data] : data_list_) {
        if (format_etc.IsCompatibleWith(*pformatetc)) {
            return S_OK;
        }
    }

    return DV_E_FORMATETC;
}


HRESULT ImmutableDataObject::GetCanonicalFormatEtc(
    FORMATETC* pformatectIn, 
    FORMATETC* pformatetcOut) {
    return E_NOTIMPL;
}


HRESULT ImmutableDataObject::SetData(FORMATETC* pformatetc, STGMEDIUM* pmedium, BOOL fRelease) {
    return E_NOTIMPL;
}


HRESULT ImmutableDataObject::EnumFormatEtc(DWORD dwDirection, IEnumFORMATETC** ppenumFormatEtc) {

    if (!ppenumFormatEtc) {
        return E_INVALIDARG;
    }

    if (dwDirection == DATADIR_SET) {
        return E_NOTIMPL;
    }

    if (dwDirection != DATADIR_GET) {
        return E_INVALIDARG;
    }

    auto this_ptr = RetainCOMPtr<ImmutableDataObject>(this);
    auto enumerator = new(std::nothrow) ImmutableDataFormatEnumerator{ std::move(this_ptr) };
    if (!enumerator) {
        return E_OUTOFMEMORY;
    }

    *ppenumFormatEtc = enumerator;
    return S_OK;
}


HRESULT ImmutableDataObject::DAdvise(
    FORMATETC* pformatetc,
    DWORD advf,
    IAdviseSink* pAdvSink,
    DWORD* pdwConnection) {
    return E_NOTIMPL;
}


HRESULT ImmutableDataObject::DUnadvise(DWORD dwConnection) {
    return E_NOTIMPL;
}


HRESULT ImmutableDataObject::EnumDAdvise(IEnumSTATDATA** ppenumAdvise) {
    return E_NOTIMPL;
}

}
