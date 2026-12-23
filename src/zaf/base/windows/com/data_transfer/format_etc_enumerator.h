#pragma once

/**
@file
    Defines the class zaf::FormatEtcEnumerator.
*/

#include <ObjIdl.h>
#include <optional>
#include <zaf/base/error/precondition_error.h>
#include <zaf/base/windows/com/com_ptr.h>
#include <zaf/base/windows/com/data_transfer/format_etc.h>

namespace zaf {

class FormatEtcEnumerator {
public:
    static FormatEtcEnumerator FromPtr(COMPtr<IEnumFORMATETC> ptr);

    const COMPtr<IEnumFORMATETC>& Ptr() const noexcept;

    std::optional<FormatEtc> Next();
    void Reset();

protected:
    explicit FormatEtcEnumerator(COMPtr<IEnumFORMATETC> ptr) noexcept;

private:
    COMPtr<IEnumFORMATETC> ptr_;
};

}
