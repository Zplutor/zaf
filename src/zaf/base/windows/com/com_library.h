#pragma once

/**
@file
    Defines the `zaf::COMLibrary` class.
*/

#include <Windows.h>
#include <optional>
#include <zaf/base/non_copyable.h>

namespace zaf {

/**
Represents an initialized COM library, which will be uninitialized when the instance is destroyed.
*/
class COMLibrary : NonCopyable {
public:
    /**
    Initializes the COM library for the current thread.

    @return
        An instance that represents the initialized COM library. The instance will uninitialize the
        COM library when it is destroyed.

    @throw zaf::COMError
        Thrown if the COM library failed to initialize.

    @details
        This method initializes the COM library for the current thread in apartment-threaded mode.

    @see zaf::COMLibrary::InitializeForOLE
    */
    [[nodiscard]]
    static COMLibrary Initialize();

    /**
    Initializes the COM library for the current thread for OLE.

    @return
        An instance that represents the initialized COM library for OLE. The instance will 
        uninitialize the COM library when it is destroyed.

    @throw zaf::COMError
        Thrown if the COM library failed to initialize.

    @see zaf::COMLibrary::Initialize
    */
    [[nodiscard]]
    static COMLibrary InitializeForOLE();

public:
    /**
    Destroys the instance and uninitializes the COM library if it was initialized.
    */
    ~COMLibrary();

    COMLibrary(COMLibrary&& other) noexcept;
    COMLibrary& operator=(COMLibrary&& other) noexcept;

private:
    COMLibrary(HRESULT init_result, bool is_for_ole) noexcept;
    void MoveFromOther(COMLibrary&& other) noexcept;
    void UninitializeIfNeeded() noexcept;

private:
    std::optional<HRESULT> init_result_;
    bool is_for_ole_{};
};

}