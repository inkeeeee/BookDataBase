#pragma once

#include <functional>
#include <string>
#include <string_view>

namespace bookdb {

struct TransparentStringLess {
    using is_transparent = void;

    bool operator()(std::string_view lhs, std::string_view rhs) const { return lhs < rhs; }

    bool operator()(std::string_view lhs, const std::string &rhs) const { return lhs < std::string_view(rhs); }

    bool operator()(const std::string &lhs, std::string_view rhs) const { return std::string_view(lhs) < rhs; }

    bool operator()(std::string_view lhs, const char *rhs) const { return lhs < std::string_view(rhs); }

    bool operator()(const char *lhs, std::string_view rhs) const { return std::string_view(lhs) < rhs; }

    bool operator()(const std::string &lhs, const std::string &rhs) const { return lhs < rhs; }

    template <typename T, typename U>
        requires std::is_convertible_v<T, std::string_view> && std::is_convertible_v<U, std::string_view>
    bool operator()(T &&lhs, U &&rhs) const {
        return std::string_view(std::forward<T>(lhs)) < std::string_view(std::forward<U>(rhs));
    }
};

struct TransparentStringEqual {
    using is_transparent = void;

    bool operator()(std::string_view lhs, std::string_view rhs) const { return lhs == rhs; }

    bool operator()(std::string_view lhs, const std::string &rhs) const { return lhs == std::string_view(rhs); }

    bool operator()(const std::string &lhs, std::string_view rhs) const { return std::string_view(lhs) == rhs; }

    bool operator()(std::string_view lhs, const char *rhs) const { return lhs == std::string_view(rhs); }

    bool operator()(const char *lhs, std::string_view rhs) const { return std::string_view(lhs) == rhs; }

    bool operator()(const std::string &lhs, const std::string &rhs) const { return lhs == rhs; }

    template <typename T, typename U>
        requires std::is_convertible_v<T, std::string_view> && std::is_convertible_v<U, std::string_view>
    bool operator()(T &&lhs, U &&rhs) const {
        return std::string_view(std::forward<T>(lhs)) == std::string_view(std::forward<U>(rhs));
    }
};

struct TransparentStringHash {
    using is_transparent = void;
    using hash_type = std::hash<std::string_view>;

    std::size_t operator()(std::string_view sv) const { return hash_type{}(sv); }

    std::size_t operator()(const std::string &s) const { return hash_type{}(std::string_view(s)); }

    std::size_t operator()(const char *s) const { return hash_type{}(std::string_view(s)); }

    template <typename T>
        requires std::is_convertible_v<T, std::string_view>
    std::size_t operator()(T &&str) const {
        return hash_type{}(std::string_view(std::forward<T>(str)));
    }
};
}  // namespace bookdb
