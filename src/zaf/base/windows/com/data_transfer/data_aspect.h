#pragma once

/**
@file
    Defines the enum zaf::DataAspect.
*/

#include <objidl.h>

namespace zaf {

enum class DataAspect {
    Content = DVASPECT_CONTENT,
    Thumbnail = DVASPECT_THUMBNAIL,
    Icon = DVASPECT_ICON,
};

}