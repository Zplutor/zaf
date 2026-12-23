#pragma once

/**
@file
    Defines the `zaf::DataAspect` enum.
*/

#include <objidl.h>

namespace zaf {

/**
Represents the aspect of the data.
*/
enum class DataAspect {

    /**
    The content of the data.
    */
    Content = DVASPECT_CONTENT,

    /**
    The thumbnail of the data.
    */
    Thumbnail = DVASPECT_THUMBNAIL,

    /**
    The icon of the data.
    */
    Icon = DVASPECT_ICON,
};

}