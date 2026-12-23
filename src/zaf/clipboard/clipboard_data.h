#pragma once

/**
@file
    Defines the class zaf::clipboard::ClipboardData.
*/

#include <zaf/base/windows/com/data_transfer/format_etc.h>
#include <zaf/base/windows/com/data_transfer/storage_medium.h>

namespace zaf::clipboard {

/**
A base class representing a kind of data in the clipboard, providing an unified interface to read
and write clipboard data.
*/
class ClipboardData {
public:
    ClipboardData() = default;
    virtual ~ClipboardData() = default;

    /**
    Writes the data to a medium according to the specified FormatEtc.

    @param format_etc
        The FormatEtc describing how the data will be written, including the format type to 
        write, and the desired medium types the method returns.

    @return
        The medium containing the data in the specified format. The type of the medium is one of 
        the types specified in the FormatEtc.

    @throw zaf::InvalidOperationError
        Thrown if the data cannot be written as specified by the FormatEtc. This includes but 
        is not limited to the following situations:
        - the format type specified in the FormatEtc is not compatible with the data;
        - none of the medium types specified in the FormatEtc are supported by the data.

    @throw zaf::InvalidDataError
        Thrown if the content of the data is invalid.

    @throw ...
        Any exceptions thrown by the overriding implementation.

    @details
        Overriding guide:
        1. Check if the data is compatible with the format type specified in the FormatEtc.
           If not, throw zaf::InvalidOperationError.
        2. Check if the target device specified in the FormatEtc is supported by the data. If
           not, throw zaf::InvalidOperationError. In general, clipboard data that is 
           device-independent may ignore this attribute.
        3. Check if the aspect and aspect index specified in the FormatEtc are supported by 
           the data. If not, throw zaf::InvalidOperationError. In general, most clipboard data 
           support DataAspect::Content only, and the aspect index is ignored.
        4. Choose the most appropriate medium type supported by the data from the medium types 
           specified in the FormatEtc. If none of the types are supported, throw
           zaf::InvalidOperationError.
        5. Write the content of the data to the chosen medium in the specified format type and 
           according to other attributes. If the content is invalid, for example, if the content 
           is empty, throw zaf::InvalidDataError.
    */
    virtual StorageMedium WriteToMedium(const FormatEtc& format_etc) const = 0;

    /**
    Reads data from the specified medium according to the specified FormatEtc.

    @param medium
        The medium from which the data will be read.

    @param format_etc
        The FormatEtc describing how the data will be read, such as the format type to 
        read.

    @throw zaf::InvalidOperationError
        Thrown if the data cannot be read from the medium as specified by the FormatEtc.
        This includes but is not limited to the following situations:
        - the type of the medium is not supported by the data;
        - the format type specified in the FormatEtc is not compatible with the data.

    @throw zaf::InvalidDataError
        Thrown if the content to be read in the medium is invalid.

    @throw ...
        Any exceptions thrown by the overriding implementation.

    @details
        Overriding guide:
        1. Check if the data is compatible with the format type specified in the FormatEtc.
           If not, throw zaf::InvalidOperationError.
        2. Check if the target device specified in the FormatEtc is supported by the data. If
           not, throw zaf::InvalidOperationError. In general, clipboard data that is 
           device-independent may ignore this attribute.
        3. Check if the aspect and aspect index specified in the FormatEtc are supported by 
           the data. If not, throw zaf::InvalidOperationError. In general, most clipboard data 
           support DataAspect::Content only, and the aspect index is ignored.
        4. Check if the type of the medium is supported by the data. If not, throw 
           zaf::InvalidOperationError. Note that the medium type specified in the FormatEtc
           is not used when reading data.
        5. Read the content from the medium in the specified format type and according to other 
           attributes. If the content in medium is invalid, for example, if the content is empty, 
           throw zaf::InvalidDataError.
    */
    virtual void ReadFromMedium(const StorageMedium& medium, const FormatEtc& format_etc) = 0;
};

}