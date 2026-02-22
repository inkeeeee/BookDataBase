#pragma once

#include "book.hpp"
#include <algorithm>
#include <string_view>

namespace bookdb::comp {

struct LessByAuthor {
    bool operator()(const Book &lhs, const Book &rhs) const { return lhs.author < rhs.author; }
};

struct LessByTitle {
    bool operator()(const Book &lhs, const Book &rhs) const { return lhs.title < rhs.title; }
};

struct LessByYear {
    bool operator()(const Book &lhs, const Book &rhs) const { return lhs.year < rhs.year; }
};

struct LessByGenre {
    bool operator()(const Book &lhs, const Book &rhs) const {
        return static_cast<int>(lhs.genre) < static_cast<int>(rhs.genre);
    }
};

struct LessByRating {
    bool operator()(const Book &lhs, const Book &rhs) const { return lhs.rating < rhs.rating; }
};

struct LessByReadCount {
    bool operator()(const Book &lhs, const Book &rhs) const { return lhs.read_count < rhs.read_count; }
};

struct GreaterByAuthor {
    bool operator()(const Book &lhs, const Book &rhs) const { return lhs.author > rhs.author; }
};

struct GreaterByTitle {
    bool operator()(const Book &lhs, const Book &rhs) const { return lhs.title > rhs.title; }
};

struct GreaterByYear {
    bool operator()(const Book &lhs, const Book &rhs) const { return lhs.year > rhs.year; }
};

struct GreaterByRating {
    bool operator()(const Book &lhs, const Book &rhs) const { return lhs.rating > rhs.rating; }
};

struct GreaterByReadCount {
    bool operator()(const Book &lhs, const Book &rhs) const { return lhs.read_count > rhs.read_count; }
};
}  // namespace bookdb::comp
