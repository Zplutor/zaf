#include <zaf/base/windows/com/data_transfer/text_data.h>
#include <zaf/base/error/invalid_data_error.h>
#include <zaf/base/error/invalid_operation_error.h>
#include <zaf/base/windows/global_mem.h>

namespace zaf {

TextData::TextData(std::wstring text) noexcept : text_(std::move(text)) {

}


const std::wstring& TextData::Text() const noexcept {
    return text_;
}


std::wstring& TextData::Text() noexcept {
    return text_;
}


StorageMedium TextData::WriteToMedium(const FormatEtc& format_etc) const {

    if (format_etc.FormatType() != ClipboardFormat::Text) {
        throw InvalidOperationError{ ZAF_SOURCE_LOCATION() };
    }

    if (format_etc.Aspect() != DataAspect::Content) {
        throw InvalidOperationError{ ZAF_SOURCE_LOCATION() };
    }

    if (!format_etc.MediumTypes().Contains(StorageMediumType::GlobalMem)) {
        throw InvalidOperationError{ ZAF_SOURCE_LOCATION() };
    }

    auto global_mem = GlobalMem::AllocMovableFromString(text_);
    return StorageMedium::FromGlobalMem(std::move(global_mem));
}


void TextData::ReadFromMedium(const StorageMedium& storage_medium, const FormatEtc& format_etc) {

    if (format_etc.FormatType() != ClipboardFormat::Text) {
        throw InvalidOperationError{ ZAF_SOURCE_LOCATION() };
    }

    if (format_etc.Aspect() != DataAspect::Content) {
        throw InvalidOperationError{ ZAF_SOURCE_LOCATION() };
    }

    if (storage_medium.Type() != StorageMediumType::GlobalMem) {
        throw InvalidOperationError{ ZAF_SOURCE_LOCATION() };
    }

    auto global_mem = storage_medium.AsGlobalMem();
    if (!global_mem) {
        throw InvalidDataError{ ZAF_SOURCE_LOCATION() };
    }

    text_ = global_mem->InterpretAsString();
}

}