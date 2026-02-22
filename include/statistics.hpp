#pragma once

#include "book_database.hpp"
#include <algorithm>
#include <boost/container/flat_map.hpp>
#include <iostream>
#include <iterator>
#include <numeric>
#include <print>
#include <random>
#include <stdexcept>
#include <string_view>

namespace bookdb {

template <BookContainerLike T, typename Comparator = TransparentStringLess>
auto buildAuthorHistogramFlat(const BookDatabase<T> &cont, Comparator comp = {}) {
    boost::container::flat_map<std::string, size_t, Comparator> hist;
    auto authors = cont.get_authors();
    for (const auto &au : authors) {
        hist[au.get()] = 0;
    }

    for (const auto &b : cont.get_books()) {
        hist[b.get().author]++;
    }

    return hist;
}

template <BookContainerLike T>
double calculateAverageRating(const BookDatabase<T> &cont) {
    if (cont.size() == 0)
        return 0;
    double res = std::transform_reduce(cont.begin(), cont.end(), double{}, std::plus<>(),
                                       [](const Book &a) { return a.rating; });
    return res / cont.size();
}

template <BookContainerLike T>
auto calculateGenreRatings(const BookDatabase<T> &cont) {
    boost::container::flat_map<Genre, double> total_rating;
    boost::container::flat_map<Genre, size_t> count;

    for (const auto &b : cont.get_books()) {
        auto it = total_rating.find(b.get().genre);
        if (it == total_rating.end()) {
            total_rating[b.get().genre] = b.get().rating;
            count[b.get().genre] = 1;
        } else {
            it->second += b.get().rating;
            count[b.get().genre]++;
        }
    }

    for (const auto g : total_rating) {
        total_rating[g.first] /= count[g.first];
    }

    return total_rating;
}

template <BookContainerLike T>
std::vector<std::reference_wrapper<const Book>> sampleRandomBooks(const BookDatabase<T> &cont, size_t cnt) {
    if (cnt == 0)
        return std::vector<std::reference_wrapper<const Book>>{};
    std::vector<std::reference_wrapper<const Book>> res;
    res.reserve(cnt);

    std::sample(cont.begin(), cont.end(), std::back_inserter(res), cnt, std::mt19937{std::random_device{}()});
    return res;
}

template <BookContainerLike T, BookComparator C>
std::vector<std::reference_wrapper<const Book>> getTopNBy(const BookDatabase<T> &cont, size_t n, C comp) {
    if (n == 0)
        return std::vector<std::reference_wrapper<const Book>>{};

    auto books = cont.get_books();
    if (n >= books.size()) {
        std::sort(books.begin(), books.end(), comp);
        return books;
    }
    std::partial_sort(books.begin(), books.begin() + n, books.end(), comp);
    return {books.begin(), books.begin() + n};
}

}  // namespace bookdb

namespace std {
template <typename Comp>
struct formatter<boost::container::flat_map<std::string, size_t, Comp>> {
    template <typename FormatContext>
    auto format(const boost::container::flat_map<std::string, size_t, Comp> &db, FormatContext &fc) const {
        format_to(fc.out(), "Histogram:\n");
        for (const auto &a : db) {
            format_to(fc.out(), "{}\t", a.first);
            format_to(fc.out(), "{}\n", a.second);
        }

        return fc.out();
    }

    constexpr auto parse(format_parse_context &ctx) {
        return ctx.begin();  // Просто игнорируем пользовательский формат
    }
};

template <>
struct formatter<boost::container::flat_map<bookdb::Genre, double>> {
    template <typename FormatContext>
    auto format(const boost::container::flat_map<bookdb::Genre, double> &db, FormatContext &fc) const {
        format_to(fc.out(), "Genre rating:\n");
        for (const auto &a : db) {
            format_to(fc.out(), "{}\t", a.first);
            format_to(fc.out(), "{}\n", a.second);
        }

        return fc.out();
    }

    constexpr auto parse(format_parse_context &ctx) {
        return ctx.begin();  // Просто игнорируем пользовательский формат
    }
};

template <>
struct formatter<std::vector<std::reference_wrapper<const bookdb::Book>>> {
    template <typename FormatContext>
    auto format(const std::vector<std::reference_wrapper<const bookdb::Book>> &db, FormatContext &fc) const {
        format_to(fc.out(), "Books:\n");
        for (const auto &a : db) {
            format_to(fc.out(), "- {}\n", a.get());
        }

        return fc.out();
    }

    constexpr auto parse(format_parse_context &ctx) {
        return ctx.begin();  // Просто игнорируем пользовательский формат
    }
};

}  // namespace std
