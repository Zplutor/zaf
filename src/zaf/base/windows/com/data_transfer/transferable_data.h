#pragma once

/**
@file
    Defines the `zaf::TransferableData` class.
*/

#include <zaf/base/windows/com/data_transfer/format_etc.h>
#include <zaf/base/windows/com/data_transfer/storage_medium.h>

namespace zaf {

/**
Represents a type of data that can be transferred through data transfer mechanisms, such as the
clipboard and drag-and-drop, providing methods to read and write the data using a storage medium.

@details
    This class is an abstract base class that defines the interface for transferable data. Each 
    derived class represents a specific type of data, such as text, image, or files, and
    implements the virtual methods to read and write the data in the specified format using a 
    storage medium.

    There are predefined transferable data classes for common data types:
    - `zaf::TextData` for text data.
    - `zaf::FileListData` for file list data.

    The concept of transferable data is a high-level abstraction defined by the ZAF framework.
*/
class TransferableData {
public:
    TransferableData() noexcept = default;
    virtual ~TransferableData() = default;

    /**
    Writes the data to a storage medium according to the specified format.

    @param format_etc
        The format describing how the data will be written, including the format type to write, 
        and the desired medium types.

    @return
        A storage medium containing the data in the specified format. The type of the storage 
        medium is the most appropriate one of the types specified in the format, chosen by the
        implementation.

    @throw zaf::InvalidOperationError
        Thrown if the data cannot be written as specified by the format. This includes but 
        is not limited to the following situations:
        - the format type specified in the format is not compatible with the data;
        - none of the medium types specified in the format are supported by the data.

    @throw zaf::InvalidDataError
        Thrown if the content of the data is invalid.

    @throw ...
        Any exceptions thrown by the implementation.

    @details
        Overriding guide:
        1. Check if the data is compatible with the format type specified in the format. If not, 
           throw `zaf::InvalidOperationError`.
        2. Check if the target device specified in the format is supported by the data. If not, 
           throw `zaf::InvalidOperationError`. In general, a transferable data that is 
           device-independent may ignore this field.
        3. Check if the aspect and aspect index specified in the format are supported by the data.
           If not, throw `zaf::InvalidOperationError`. In general, most transferable data support
           `DataAspect::Content` only, and the aspect index is ignored.
        4. Choose the most appropriate storage medium type supported by the data from the medium
           types specified in the format. If none of the types are supported, throw 
           `zaf::InvalidOperationError`.
        5. Create the storage medium and write the content of the data to it. If the content is
           invalid, for example, an empty content which is not allowed by the format, throw 
           `zaf::InvalidDataError`.
    */
    virtual StorageMedium WriteToMedium(const FormatEtc& format_etc) const = 0;

    /**
    Reads data from the specified storage medium according to the specified format.

    @param storage_medium
        The storage medium from which the data will be read.

    @param format_etc
        The format describing how the data will be read, such as the format type to read.

    @throw zaf::InvalidOperationError
        Thrown if the data cannot be read from the storage medium as specified by the format.
        This includes but is not limited to the following situations:
        - the type of the storage medium is not supported by the data;
        - the format type specified in the FormatEtc is not compatible with the data.

    @throw zaf::InvalidDataError
        Thrown if the content to be read in the storage medium is invalid.

    @throw ...
        Any exceptions thrown by the implementation.

    @details
        Overriding guide:
        1. Check if the data is compatible with the format type specified in the format. If not, 
           throw `zaf::InvalidOperationError`.
        2. Check if the target device specified in the format is supported by the data. If not, 
           throw `zaf::InvalidOperationError`. In general, a transferable data that is 
           device-independent may ignore this field.
        3. Check if the aspect and aspect index specified in the format are supported by the data.
           If not, throw `zaf::InvalidOperationError`. In general, most transferable data support 
           `DataAspect::Content` only, and the aspect index is ignored.
        4. Check if the type of the storage medium is supported by the data. If not, throw 
           `zaf::InvalidOperationError`. Note that the storage medium types specified in the format
           are not used when reading data.
        5. Read the content from the storage medium. If the content in the storage medium is
           invalid, for example, an empty content which is not allowed by the data, throw 
           `zaf::InvalidDataError`.
    */
    virtual void ReadFromMedium(
        const StorageMedium& storage_medium,
        const FormatEtc& format_etc) = 0;
};

}