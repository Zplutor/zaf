#pragma once

namespace zaf {

/**
An utility base class to indicate that a class is non copyable but movable.
*/
class NonCopyable {
public:
    NonCopyable() noexcept = default;
    ~NonCopyable() = default;

    NonCopyable(const NonCopyable&) = delete;
    NonCopyable& operator=(const NonCopyable&) = delete;

    NonCopyable(NonCopyable&&) noexcept = default;
    NonCopyable& operator=(NonCopyable&&) noexcept = default;
};


/**
An utility base class to indicate that a class is non copyable and non movable.
*/
class NonCopyableNonMovable {
public:
    NonCopyableNonMovable() noexcept = default;
    ~NonCopyableNonMovable() = default;

    NonCopyableNonMovable(const NonCopyableNonMovable&) = delete;
    NonCopyableNonMovable& operator=(const NonCopyableNonMovable&) = delete;

    NonCopyableNonMovable(NonCopyableNonMovable&&) = delete;
    NonCopyableNonMovable& operator=(NonCopyableNonMovable&&) = delete;
};

}