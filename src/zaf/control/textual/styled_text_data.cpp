#include <zaf/control/textual/styled_text_data.h>
#include <zaf/base/error/invalid_operation_error.h>
#include <zaf/xml/xml_serialization.h>

using namespace zaf::clipboard;

namespace zaf::textual {

ClipboardFormat StyledTextData::FormatType() {
    static ClipboardFormat format_type = ClipboardFormat::RegisterFormat(L"zaf.StyledText");
    return format_type;
}


StyledTextData::StyledTextData(StyledText styled_text) : 
    styled_text_(std::move(styled_text)) {

}


StorageMedium StyledTextData::WriteToMedium(const DataDescriptor& data_descriptor) const {

    if (!HasFlag(data_descriptor.MediumTypes(), StorageMediumType::GlobalMem)) {
        throw InvalidOperationError{ ZAF_SOURCE_LOCATION() };
    }

    if (data_descriptor.Aspect() != DataAspect::Content) {
        throw InvalidOperationError{ ZAF_SOURCE_LOCATION() };
    }

    if (data_descriptor.FormatType() == ClipboardFormat::Text) {
        return StorageMedium::FromString(styled_text_.Text());
    }
    else if (data_descriptor.FormatType() == FormatType()) {
        return WriteToStyledTextFormat();
    }

    throw InvalidOperationError{ ZAF_SOURCE_LOCATION() };
}


StorageMedium StyledTextData::WriteToStyledTextFormat() const {

    auto global_mem = GlobalMem::AllocMovable(1);
    {
        auto stream = MemoryStream::CreateOverGlobalMem(global_mem);
        XMLSerialize(styled_text_, stream, { .code_page = CodePage::UTF8 });
    }

    return StorageMedium::FromGlobalMem(std::move(global_mem));
}


void StyledTextData::ReadFromMedium(
    const StorageMedium& medium,
    const DataDescriptor& data_descriptor) {

    if (medium.Type() != StorageMediumType::GlobalMem) {
        throw InvalidOperationError{ ZAF_SOURCE_LOCATION() };
    }

    if (data_descriptor.Aspect() != DataAspect::Content) {
        throw InvalidOperationError{ ZAF_SOURCE_LOCATION() };
    }

    styled_text_ = ReadStyledText(medium, data_descriptor);
}


StyledText StyledTextData::ReadStyledText(
    const StorageMedium& medium,
    const DataDescriptor& data_descriptor) {

    if (data_descriptor.FormatType() == ClipboardFormat::Text) {
        return StyledText{ medium.ToString() };
    }
    else if (data_descriptor.FormatType() == FormatType()) {
        return ReadWithStyledTextFormat(medium);
    }

    throw InvalidOperationError{ ZAF_SOURCE_LOCATION() };
}


StyledText StyledTextData::ReadWithStyledTextFormat(const StorageMedium& medium) {

    StyledText result;
    medium.VisitGlobalMem([&result](const GlobalMem& global_mem) {
        auto stream = MemoryStream::CreateOverGlobalMem(global_mem);
        XMLDeserialize(result, stream, { .code_page = CodePage::UTF8 });
    });

    return result;
}

}