#pragma once

#include <format>
#include <stdexcept>
#include <string_view>

namespace bookdb {

enum class Genre { Fiction, NonFiction, SciFi, Biography, Mystery, Unknown };

constexpr Genre GenreFromString(std::string_view genre_str) {
    if (genre_str == "Fiction")
        return Genre::Fiction;
    if (genre_str == "Mystery")
        return Genre::Mystery;
    if (genre_str == "NonFiction")
        return Genre::NonFiction;
    if (genre_str == "SciFi")
        return Genre::SciFi;
    if (genre_str == "Biography")
        return Genre::Biography;

    throw std::logic_error{std::string("Unsupported genre string: ") + genre_str.data()};
}

struct Book {
    std::string author;
    std::string title;

    int year;
    Genre genre;
    double rating;
    int read_count;

    constexpr Book(std::string_view t, std::string_view a, int y, Genre g, double r, int rc)
        : author(a), title(t), year(y), genre(g), rating(r), read_count(rc) {}
    constexpr Book(std::string_view t, std::string_view a, int y, std::string_view g, double r, int rc)
        : author(a), title(t), year(y), genre(GenreFromString(g)), rating(r), read_count(rc) {}
};
}  // namespace bookdb

namespace std {
template <>
struct formatter<bookdb::Genre, char> {
    template <typename FormatContext>
    auto format(const bookdb::Genre g, FormatContext &fc) const {
        std::string genre_str;
        // clang-format off
        using bookdb::Genre;
        switch (g) {
        case Genre::Fiction: genre_str = "Fiction"; break;
        case Genre::Mystery: genre_str = "Mystery"; break;
        case Genre::NonFiction: genre_str = "NonFiction"; break;
        case Genre::SciFi: genre_str = "SciFi"; break;
        case Genre::Biography: genre_str = "Biography"; break;
        case Genre::Unknown: genre_str = "Unknown"; break;
        default:
            throw logic_error{"Unsupported bookdb::Genre"};
        }
        // clang-format on
        return format_to(fc.out(), "{}", genre_str);
    }

    constexpr auto parse(format_parse_context &ctx) {
        return ctx.begin();  // Просто игнорируем пользовательский формат
    }
};

template <>
struct formatter<bookdb::Book, char> {
    template <typename FormatContext>
    auto format(const bookdb::Book b, FormatContext &fc) const {
        return format_to(fc.out(), "author : {}, title : {}, year : {}, genre : {}, rating : {:.1f}, read_count : {}",
                         b.author, b.title, b.year, b.genre, b.rating, b.read_count);
    }

    constexpr auto parse(format_parse_context &ctx) {
        return ctx.begin();  // Просто игнорируем пользовательский формат
    }
};
}  // namespace std
