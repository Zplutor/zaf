#pragma once

#include <zaf/core/object/object.h>

namespace zaf {

class EventInfo {
public:
    explicit EventInfo(std::shared_ptr<Object> source) noexcept : source_(std::move(source)) {

    }

    virtual ~EventInfo() = default;

    const std::shared_ptr<Object>& Source() const noexcept {
        return source_;
    }

private:
    std::shared_ptr<Object> source_;
};

}