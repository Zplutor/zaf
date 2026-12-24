#include <zaf/base/windows/com/data_transfer/text_data.h>
#include <zaf/base/error/invalid_operation_error.h>
#include <zaf/base/windows/global_mem.h>

namespace zaf::clipboard {

TextData::TextData(std::wstring text) : text_(std::move(text)) {

}


StorageMedium TextData::WriteToMedium(const FormatEtc& format_etc) const {

    if (format_etc.Format() != ClipboardFormat::Text) {
        throw InvalidOperationError{ ZAF_SOURCE_LOCATION() };
    }

    if (format_etc.Aspect() != DataAspect::Content) {
        throw InvalidOperationError{ ZAF_SOURCE_LOCATION() };
    }

    if (!format_etc.MediumTypes().Contains(StorageMediumType::GlobalMem)) {
        throw InvalidOperationError{ ZAF_SOURCE_LOCATION() };
    }

    return StorageMedium::FromGlobalMem(GlobalMem::AllocMovableFromString(text_));
}


void TextData::ReadFromMedium(const StorageMedium& medium, const FormatEtc& format_etc) {

    if (format_etc.Format() != ClipboardFormat::Text) {
        throw InvalidOperationError{ ZAF_SOURCE_LOCATION() };
    }

    if (format_etc.Aspect() != DataAspect::Content) {
        throw InvalidOperationError{ ZAF_SOURCE_LOCATION() };
    }

    if (medium.Type() != StorageMediumType::GlobalMem) {
        throw InvalidOperationError{ ZAF_SOURCE_LOCATION() };
    }

    auto global_mem = medium.AsGlobalMem();
    auto lock = global_mem->Lock();
    text_ = reinterpret_cast<const wchar_t*>(lock.Pointer());
}

}