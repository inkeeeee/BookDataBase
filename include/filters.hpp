#pragma once

#include <algorithm>
#include <functional>

#include "book.hpp"
#include "concepts.hpp"

namespace bookdb {

auto YearBetween(size_t min_year, size_t max_year) {
    return [min_year, max_year](const Book &book) -> bool { return book.year >= min_year && book.year <= max_year; };
}

auto RatingAbove(double min_rating) {
    return [min_rating](const Book &book) -> bool { return book.rating >= min_rating; };
}

auto GenreIs(Genre target_genre) {
    return [target_genre](const Book &book) -> bool { return book.genre == target_genre; };
}

template <BookPredicate... Predicates>
auto all_of(Predicates... preds) {
    return [... preds = std::move(preds)](const Book &book) -> bool { return (preds(book) && ...); };
}

template <BookPredicate... Predicates>
auto any_of(Predicates... preds) {
    return [... preds = std::move(preds)](const Book &book) -> bool { return (preds(book) || ...); };
}

template <BookPredicate P, BookIterator It>
std::vector<std::reference_wrapper<const Book>> filterBooks(It first, It last, P pred) {
    std::vector<std::reference_wrapper<const Book>> res;
    std::copy_if(first, last, std::back_inserter(res), pred);
    return res;
}

}  // namespace bookdb
