#pragma once

/**
@file
    Defines the enum zaf::MediumType.
*/

#include <ObjIdl.h>
#include <zaf/base/flags_enum.h>

namespace zaf {

enum class MediumType {
    Null = TYMED_NULL,
    GlobalMem = TYMED_HGLOBAL,
    File = TYMED_FILE,
};

ZAF_ENABLE_FLAGS_ENUM(MediumType);

}