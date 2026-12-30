#pragma once

/**
@file 
    Defines the `zaf::Clipboard` class.
*/

#include <string>
#include <zaf/base/windows/com/data_transfer/data_object.h>

namespace zaf {

/**
Represents the system clipboard.

@details
    This class is not allowed to be instantiated, and all of its methods are static. 

    The clipboard facilities are based on the OLE, `zaf::COMLibrary::InitializeForOLE()` must be 
    called beforing using the clipboard.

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
        The data object to set to the clipboard.

    @throw zaf::COMError
        Thrown if fails to set the data object.

    @details
        This method uses `OleSetClipboard()` to set the data object to the clipboard.

        The data object is kept in the clipboard until it is replaced or the application exits. Its
        content is defered to be rendered until it is requested. In order to make the content still 
        available after the application exits, call `Flush()` method to render the content 
        immediately.

    @see zaf::Clipboard::Clear()
    @see zaf::Clipboard::Flush()
    */
    static void SetDataObject(const DataObject& data_object);

    /**
    Clears the content of the clipboard.

    @throw zaf::COMError
        Thrown if fails to clear the clipboard.

    @details
        This method uses `OleSetClipboard()` with a null data object to empty the clipboard.
    */
    static void Clear();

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

    @throw std::bad_alloc

    @throw zaf::COMError
        Thrown if the text cannot be retrieved.

    @throw zaf::Win32Error
        Thrown if fails to read the text from the global memory.

    @throw zaf::InvalidDataError
        Thrown if the text data is invalid.

    @details
        This method is a convenience method that is equivalent to 
        `zaf::Clipboard::GetDataObject().GetText()`.
    */
    static std::wstring GetText();

    /**
    Sets the specified text content to the clipboard.

    @param text
        The text content to be set to the clipboard.

    @throw zaf::COMError
        Thrown if the text cannot be set.

    @throw zaf::Win32Error
        Thrown if fails to write the text to the global memory.

    @details
        This method is a convenience method that is equivalent to create an immutable data object
        with the specified text using `zaf::ImmutableDataObjectBuilder`, and call
        `zaf::Clipboard::SetDataObject()` with the data object.

    @see zaf::Clipboard::Flush()
    @see zaf::Clipboard::SetDataObject()
    */
    static void SetText(std::wstring text);

private:
    Clipboard() = default;
};

}