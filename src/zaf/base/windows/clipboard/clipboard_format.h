#pragma once

/**
@file
    Defines the `zaf::ClipboardFormat` class.
*/

#include <Windows.h>
#include <cstdint>
#include <string>

namespace zaf {

/**
Represents the data format of the clipboard content.
*/
class ClipboardFormat {
public:
    /**
    Registers a new system-wide clipboard format with the specified name.

    @param format_name
        The name of the clipboard format to register.

    @return
        The registered clipboard format.

    @throw zaf::Win32Error
        Thrown if the clipboard format registration fails.

    @details
        If the specified format name has already been registered, the existing clipboard format 
        will be returned. This allows applications to share data in the same format using the same
        format name. Note that the format name comparison is case-insensitive.

        Registered clipboard formats must use `HGLOBAL` as the data medium.
    */
    static ClipboardFormat RegisterFormat(const std::wstring& format_name);

    /**
    Creates an application-wide private clipboard format with the specified value.

    @param private_format_value
        The value of the private clipboard format to create.

    @return
        The created private clipboard format.
    */
    static constexpr ClipboardFormat MakePrivateFormat(
        std::uint8_t private_format_value) noexcept {

        return ClipboardFormat{ static_cast<CLIPFORMAT>(CF_PRIVATEFIRST + private_format_value) };
    }

    /**
    Represents an indeterminate clipboard format.
    */
    static const ClipboardFormat Indeterminate;

    /**
    Represents the unicode text clipboard format, equivalent to `CF_UNICODETEXT`.
    */
    static const ClipboardFormat Text;

    /**
    Represents the drop files clipboard format, equivalent to `CF_HDROP`.
    */
    static const ClipboardFormat DropFiles;

public:
    /**
    Constructs an indeterminate clipboard format.
    */
    constexpr ClipboardFormat() noexcept = default;

    /**
    Constructs a clipboard format with the specified value.

    @param value
        The value of the clipboard format.
    */
    constexpr explicit ClipboardFormat(CLIPFORMAT value) noexcept : value_(value) {

    }

    constexpr ClipboardFormat(const ClipboardFormat&) noexcept = default;
    constexpr ClipboardFormat& operator=(const ClipboardFormat&) noexcept = default;

    /**
    Gets the value of the clipboard format.

    @return
        The value of the clipboard format.
    */
    constexpr CLIPFORMAT Value() const noexcept {
        return value_;
    }
    
    /**
    Converts the clipboard format to a `CLIPFORMAT` value.

    @return
        The value of the clipboard format.
    */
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