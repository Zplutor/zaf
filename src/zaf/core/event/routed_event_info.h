#pragma once

#include <zaf/core/event/event_info.h>

namespace zaf {

class RoutedEventSharedState {
public:
    explicit RoutedEventSharedState(std::shared_ptr<Object> source) noexcept : 
        source_(std::move(source)) {

    }

    virtual ~RoutedEventSharedState() = default;

    const std::shared_ptr<Object>& Source() const noexcept {
        return source_;
    }

    bool IsHandled() const noexcept {
        return is_handled_;
    }

    void MarkAsHandled() noexcept {
        is_handled_ = true;
    }

private:
    std::shared_ptr<Object> source_;
    bool is_handled_{};
};


class RoutedEventInfo : public EventInfo {
public:
    RoutedEventInfo(
        std::shared_ptr<RoutedEventSharedState> state,
        std::shared_ptr<Object> sender) noexcept
        :
        EventInfo(state->Source()),
        state_(std::move(state)),
        sender_(std::move(sender)) {

    }

    const std::shared_ptr<Object>& Sender() const noexcept {
        return sender_;
    }

    bool IsHandled() const noexcept {
        return state_->IsHandled();
    }

    void MarkAsHandled() const noexcept {
        state_->MarkAsHandled();
    }

private:
    std::shared_ptr<RoutedEventSharedState> state_;
    std::shared_ptr<Object> sender_;
};

}
