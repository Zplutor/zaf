#pragma once

/**
@file
    Defines the enum zaf::StorageMediumType.
*/

#include <ObjIdl.h>
#include <zaf/base/flags_enum.h>

namespace zaf {

enum class StorageMediumType {
    Null = TYMED_NULL,
    GlobalMem = TYMED_HGLOBAL,
    File = TYMED_FILE,
};

ZAF_ENABLE_FLAGS_ENUM(StorageMediumType);

}