#include <zaf/base/windows/clipboard/clipboard_format.h>
#include <zaf/base/windows/win32_error.h>

namespace zaf {

ClipboardFormat ClipboardFormat::RegisterFormat(const std::wstring& format_name) {
    auto format_type = RegisterClipboardFormat(format_name.c_str());
    if (format_type == 0) {
        ZAF_THROW_WIN32_ERROR(GetLastError());
    }
    return ClipboardFormat{ static_cast<CLIPFORMAT>(format_type) };
}

}