#pragma once

#include <concepts>
#include <iterator>

#include "book.hpp"

namespace bookdb {

template <typename T>
concept BookContainerLike = requires(T &cont) {
    { cont.begin() } -> std::input_iterator;
    { cont.size() } -> std::convertible_to<std::size_t>;
    { cont.empty() } -> std::convertible_to<bool>;
    requires std::same_as<typename T::value_type, Book>;
};

template <typename T>
concept BookIterator = std::input_iterator<T> && requires(T it) {
    { *it } -> std::convertible_to<const Book &>;
};

template <typename S, typename I>
concept BookSentinel = std::sentinel_for<S, I> && BookIterator<I>;

template <typename P>
concept BookPredicate = requires(P pred, const Book &b) {
    { pred(b) } -> std::convertible_to<bool>;
};

template <typename C>
concept BookComparator = requires(C comp, const Book &a, const Book &b) {
    { comp(a, b) } -> std::convertible_to<bool>;
};

}  // namespace bookdb
