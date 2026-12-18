#pragma once

#include <objidl.h>
#include <filesystem>
#include <functional>
#include <string_view>
#include <zaf/base/windows/global_mem.h>
#include <zaf/base/non_copyable.h>
#include <zaf/base/windows/com/data_transfer/medium_type.h>

namespace zaf {

class Medium {
public:
    /**
    Creates a medium from specified string, using movable global memory as storage.
    */
    static Medium FromString(std::wstring_view string);
    static Medium FromGlobalMem(GlobalMem global_mem);

public:
    Medium() = default;
    explicit Medium(const STGMEDIUM& inner);

    ~Medium();

    Medium(const Medium& other);
    Medium& operator=(const Medium& other);

    Medium(Medium&& other);
    Medium& operator=(Medium&& other);

    MediumType Type() const {
        return static_cast<MediumType>(inner_.tymed);
    }

    void Reset(const STGMEDIUM& new_inner = {});

    [[nodiscard]]
    STGMEDIUM Detach();

    const STGMEDIUM& Inner() const {
        return inner_;
    }

    void VisitGlobalMem(const std::function<void(const GlobalMem&)>& visitor) const;

    /**
    Gets string from global memory.

    @throw std::bad_alloc

    @throw zaf::PreconditionError
        Medium type is not global memory.

    @throw zaf::Win32Error
        Fails to get string from global memory.

    @throw zaf::InvalidDataError
        The content in global memory is not a valid string.
    */
    std::wstring ToString() const;

private:
    STGMEDIUM inner_{};
};

}