#include <zaf/base/windows/com/com_library.h>

static_assert(!std::is_copy_constructible_v<zaf::COMLibrary>);
static_assert(!std::is_copy_assignable_v<zaf::COMLibrary>);

static_assert(std::is_move_constructible_v<zaf::COMLibrary>);
static_assert(std::is_move_assignable_v<zaf::COMLibrary>);