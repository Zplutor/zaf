#pragma once

#include <Windows.h>
#include <cstdint>
#include <string>

namespace zaf {

class ClipboardFormat {
public:
    static ClipboardFormat RegisterFormat(const std::wstring& format_name);

    static constexpr ClipboardFormat MakePrivateFormat(
        std::uint16_t private_format_value) noexcept {

        return ClipboardFormat{ static_cast<CLIPFORMAT>(CF_PRIVATEFIRST + private_format_value) };
    }

    static const ClipboardFormat Indeterminate;
    static const ClipboardFormat Text;
    static const ClipboardFormat DropFiles;

public:
    constexpr ClipboardFormat() noexcept = default;

    constexpr explicit ClipboardFormat(CLIPFORMAT value) noexcept : value_(value) {

    }

    constexpr ClipboardFormat(const ClipboardFormat&) noexcept = default;
    constexpr ClipboardFormat& operator=(const ClipboardFormat&) noexcept = default;

    constexpr CLIPFORMAT Value() const noexcept {
        return value_;
    }

    constexpr explicit operator CLIPFORMAT() const noexcept {
        return value_;
    }

    constexpr friend auto operator<=>(ClipboardFormat, ClipboardFormat) noexcept = default;

private:
    CLIPFORMAT value_{};
};

inline constexpr ClipboardFormat ClipboardFormat::Indeterminate{};
inline constexpr ClipboardFormat ClipboardFormat::Text{ CF_UNICODETEXT };
inline constexpr ClipboardFormat ClipboardFormat::DropFiles{ CF_HDROP };

}