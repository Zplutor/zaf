#pragma once

/**
@file
    Defines the `zaf::FormatEtcEnumerator` class.
*/

#include <ObjIdl.h>
#include <optional>
#include <zaf/base/windows/com/com_ptr.h>
#include <zaf/base/windows/com/data_transfer/format_etc.h>

namespace zaf {

/**
Represents an enumerator that enumerates supported formats of a data object.
*/
class FormatEtcEnumerator {
public:
    static FormatEtcEnumerator FromPtr(COMPtr<IEnumFORMATETC> ptr);

    const COMPtr<IEnumFORMATETC>& Ptr() const noexcept;

    /**
    Retrieves the current format and moves the enumeration cursor to the next format.

    @return
        The current format if the enumeration cursor is not at the end; otherwise, `std::nullopt`.

    @throw zaf::COMError
        Thrown if the operations fails.
    */
    std::optional<FormatEtc> Next();

    /**
    Resets the enumeration cursor to the beginning of the formats.

    @throw zaf::COMError
        Thrown if the operation fails.
    */
    void Reset();

protected:
    explicit FormatEtcEnumerator(COMPtr<IEnumFORMATETC> ptr) noexcept;

private:
    COMPtr<IEnumFORMATETC> ptr_;
};

}
