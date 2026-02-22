#pragma once

#include <print>
#include <set>
#include <span>
#include <string>
#include <string_view>
#include <vector>

#include "book.hpp"
#include "concepts.hpp"
#include "heterogeneous_lookup.hpp"

namespace bookdb {

template <BookContainerLike BookContainer = std::vector<Book>>
class BookDatabase {
public:
    using value_type = Book;
    using reference = Book &;
    using size_type = BookContainer::size_type;
    using const_reference = const Book &;
    using difference_type = BookContainer::difference_type;
    using iterator = BookContainer::iterator;
    using reverse_iterator = BookContainer::reverse_iterator;
    using const_iterator = BookContainer::const_iterator;
    using const_reverse_iterator = BookContainer::const_reverse_iterator;

    using AuthorContainer = std::set<std::string>;

    BookDatabase() = default;

    BookDatabase(const BookDatabase &) = default;
    BookDatabase(BookDatabase &&) = default;
    BookDatabase &operator=(const BookDatabase &) = default;
    BookDatabase &operator=(BookDatabase &&) = default;
    ~BookDatabase() = default;

    BookDatabase(std::initializer_list<Book> il) : books_(il) {
        for (const auto &book : books_) {
            add_author(book.author);
        }
    }

    void clear() noexcept {
        books_.clear();
        authors_.clear();
    }

    size_type size() const noexcept { return books_.size(); }
    bool empty() const noexcept { return books_.empty(); }

    iterator begin() noexcept { return books_.begin(); };
    const_iterator begin() const noexcept { return books_.begin(); };
    const_iterator cbegin() const noexcept { return books_.cbegin(); };
    reverse_iterator rbegin() noexcept { return books_.rbegin(); }
    const_reverse_iterator rbegin() const noexcept { return books_.rbegin(); }
    const_reverse_iterator crbegin() const noexcept { return books_.crbegin(); }
    iterator end() noexcept { return books_.end(); }
    const_iterator end() const noexcept { return books_.end(); }
    const_iterator cend() const noexcept { return books_.cend(); }
    iterator rend() noexcept { return books_.rend(); }
    const_iterator rend() const noexcept { return books_.rend(); }
    const_iterator crend() const noexcept { return books_.crend(); }

    template <typename... Args>
        requires(std::is_constructible_v<Book, Args...>)
    reference emplace_back(Args &&...args) {
        Book &value = books_.emplace_back(std::forward<Args>(args)...);
        try {
            add_author(value.author);
        } catch (...) {
            books_.pop_back();
            throw;
        }

        return value;
    };

    void push_back(const Book &b) { emplace_back(b); }

    void push_back(Book &&b) { emplace_back(std::move(b)); }

    std::vector<std::reference_wrapper<const Book>> get_books() const {
        return std::vector<std::reference_wrapper<const Book>>(books_.begin(), books_.end());
    }

    std::vector<std::reference_wrapper<const std::string>> get_authors() const {
        std::vector<std::reference_wrapper<const std::string>> res;
        res.reserve(authors_.size());

        for (const auto &it : authors_)
            res.emplace_back(it);
        return res;
    }

private:
    void add_author(const std::string &author) { authors_.emplace(author); }

    BookContainer books_;
    AuthorContainer authors_;
};

}  // namespace bookdb

namespace std {
template <>
struct formatter<bookdb::BookDatabase<std::vector<bookdb::Book>>> {
    template <typename FormatContext>
    auto format(const bookdb::BookDatabase<std::vector<bookdb::Book>> &db, FormatContext &fc) const {

        format_to(fc.out(), "BookDatabase (size = {}): ", db.size());

        format_to(fc.out(), "Books:\n");
        for (const auto &book : db.get_books()) {
            format_to(fc.out(), "- {}\n", book.get());
        }

        format_to(fc.out(), "Authors:\n");
        for (const auto &author : db.get_authors()) {
            format_to(fc.out(), "- {}\n", author.get());
        }
        return fc.out();
    }

    constexpr auto parse(format_parse_context &ctx) {
        return ctx.begin();  // Просто игнорируем пользовательский формат
    }
};
}  // namespace std
