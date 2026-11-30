#pragma once

#include <zaf/core/event/event_info.h>

namespace zaf {

class TextBox;

namespace textual {

class SelectionChangedInfo : public EventInfo {
public:
    explicit SelectionChangedInfo(std::shared_ptr<TextBox> source);
};

}
}