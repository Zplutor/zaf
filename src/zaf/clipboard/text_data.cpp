#include <zaf/clipboard/text_data.h>
#include <zaf/base/error/invalid_operation_error.h>
#include <zaf/base/windows/global_mem.h>

namespace zaf::clipboard {

TextData::TextData(std::wstring text) : text_(std::move(text)) {

}


StorageMedium TextData::WriteToMedium(const DataDescriptor& data_descriptor) const {

    if (data_descriptor.FormatType() != ClipboardFormat::Text) {
        throw InvalidOperationError{ ZAF_SOURCE_LOCATION() };
    }

    if (data_descriptor.Aspect() != DataAspect::Content) {
        throw InvalidOperationError{ ZAF_SOURCE_LOCATION() };
    }

    if (!HasFlag(data_descriptor.MediumTypes(), StorageMediumType::GlobalMem)) {
        throw InvalidOperationError{ ZAF_SOURCE_LOCATION() };
    }

    return StorageMedium::FromGlobalMem(GlobalMem::AllocMovableFromString(text_));
}


void TextData::ReadFromMedium(const StorageMedium& medium, const DataDescriptor& data_descriptor) {

    if (data_descriptor.FormatType() != ClipboardFormat::Text) {
        throw InvalidOperationError{ ZAF_SOURCE_LOCATION() };
    }

    if (data_descriptor.Aspect() != DataAspect::Content) {
        throw InvalidOperationError{ ZAF_SOURCE_LOCATION() };
    }

    if (medium.Type() != StorageMediumType::GlobalMem) {
        throw InvalidOperationError{ ZAF_SOURCE_LOCATION() };
    }

    medium.VisitGlobalMem([this](const GlobalMem& global_mem) {
        auto lock = global_mem.Lock();
        text_ = reinterpret_cast<const wchar_t*>(lock.Pointer());
    });
}

}