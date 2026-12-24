#pragma once

/**
@file 
    Defines the `zaf::Clipboard` class.
*/

#include <optional>
#include <string_view>
#include <zaf/base/windows/com/data_transfer/data_object.h>

namespace zaf {

/**
Represents the system clipboard.

@details
    This class is not allowed to be instantiated, and all of its methods are static. 

    `zaf::COMLibrary::InitializeForOLE()` must be called before using the clipboard facilities.

@see zaf::COMLibrary::InitializeForOLE()
*/
class Clipboard {
public:
    /**
    Retrieves a data object containing the content stored in the clipboard.

    @return
        A data object retrieved from the clipboard, even if the clipboard is empty.

    @throw zaf::COMError
        Thrown if fails to retrieve the data object.

    @details
        This method uses `OleGetClipboard()` to retrieve the data object.
    */
    static DataObject GetDataObject();

    /**
    Sets the specified data object to the clipboard.

    @param data_object
        The data object to set to the clipboard. If it is `std::nullopt`, the clipboard is emptied.

    @throw zaf::COMError
        Thrown if fails to set the data object.

    @details
        This method uses `OleSetClipboard()` to set the data object to the clipboard.

        The data object is kept in the clipboard until it is replaced or the application exits. Its
        content is defered to be rendered until it is requested. In order to make the content still 
        available after the application exits, call `Flush()` method to render the content 
        immediately.

    @see zaf::Clipboard::Flush()
    */
    static void SetDataObject(const std::optional<DataObject>& data_object);

    /**
    Flushes the content in the data object to the clipboard.

    @throw zaf::COMError
        Thrown if fails to flush the content.

    @details
        This method uses `OleFlushClipboard()` to flush the content.

        After this method is called, the content in the data object previously set to the clipboard 
        will be rendered immediately and kept in the clipboard even after the application exits.
        And the data object is no longer kept in the clipboard.
    */
    static void Flush();

    /**
    Retrieves text content from the clipboard.

    @return
        The text content in the clipboard.

    @throw zaf::COMError
        Thrown if fails to retrieve text content from the clipboard.
    */
    static std::wstring GetText();

    /**
    Sets the specified text content to the clipboard.

    @param text
        The text content to be set to the clipboard.

    @throw zaf::Win32Error
        Thrown if fails to set text content to the clipboard.

    @details
        The text will be set as a CF_UNICODETEXT format data.
    */
    static void SetText(std::wstring_view text);

public:
    /**
    Deleted default constructor, forbids instantiation.
    */
    Clipboard() = delete;
};

}