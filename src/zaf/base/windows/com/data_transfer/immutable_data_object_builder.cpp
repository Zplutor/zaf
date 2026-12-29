#include <zaf/base/windows/com/data_transfer/immutable_data_object_builder.h>
#include <zaf/base/error/precondition_error.h>
#include <zaf/base/windows/com/data_transfer/internal/immutable_data_object.h>
#include <zaf/base/windows/com/data_transfer/text_data.h>

namespace zaf {

void ImmutableDataObjectBuilder::AddData(
    const FormatEtc& format_etc, 
    std::shared_ptr<TransferableData> data) {

    ZAF_EXPECT(data);

    data_list_.emplace_back(format_etc, std::move(data));
}


void ImmutableDataObjectBuilder::AddText(std::wstring text) {

    auto text_data = std::make_shared<TextData>(std::move(text));
    data_list_.emplace_back(FormatEtc{ ClipboardFormat::Text }, std::move(text_data));
}


DataObject ImmutableDataObjectBuilder::Build() {

    auto ptr = MakeCOMPtr<internal::ImmutableDataObject>(std::move(data_list_));
    return DataObject::FromPtr(std::move(ptr));
}

}