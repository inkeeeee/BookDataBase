// test_bookdb.cpp
#include <chrono>
#include <deque>
#include <gtest/gtest.h>
#include <random>
#include <set>
#include <vector>

#include "book_database.hpp"
#include "comparators.hpp"
#include "filters.hpp"
#include "statistics.hpp"

using namespace bookdb;
using namespace ::testing;

// Тесты для concepts.hpp
TEST(ConceptsTest, BookContainerLikeConcept) {
    EXPECT_TRUE((BookContainerLike<std::vector<Book>>));
    EXPECT_TRUE((BookContainerLike<std::deque<Book>>));

    struct NotContainer {
        void begin() {}
        size_t size() { return 0; }
        bool empty() { return true; }
    };
    EXPECT_FALSE((BookContainerLike<NotContainer>));
}

// Тесты для BookDatabase
class BookDatabaseTest : public Test {
protected:
    void SetUp() override {
        db.push_back({"The Hobbit", "Tolkien", 1937, Genre::Fiction, 4.5, 100});
        db.push_back({"1984", "Orwell", 1949, Genre::Fiction, 4.8, 200});
        db.push_back({"Brief History", "Hawking", 1988, Genre::NonFiction, 4.6, 150});
    }

    BookDatabase<> db;
};

TEST_F(BookDatabaseTest, TypeAliases) {
    EXPECT_TRUE((std::is_same_v<BookDatabase<>::value_type, Book>));
    EXPECT_TRUE((std::is_same_v<BookDatabase<>::reference, Book &>));
    EXPECT_TRUE((std::is_same_v<BookDatabase<>::const_reference, const Book &>));
    EXPECT_TRUE((std::is_same_v<BookDatabase<>::size_type, size_t>));
    EXPECT_TRUE((std::is_same_v<BookDatabase<>::iterator, std::vector<Book>::iterator>));
}

TEST_F(BookDatabaseTest, Construction) {
    BookDatabase<> db1;
    EXPECT_TRUE(db1.empty());
    EXPECT_EQ(0, db1.size());

    BookDatabase<> db2{Book{"Test", "Author", 2020, Genre::Fiction, 5.0, 10}};
    EXPECT_EQ(1, db2.size());
}

TEST_F(BookDatabaseTest, PushBack) {
    Book newBook{"Dune", "Herbert", 1965, Genre::SciFi, 4.9, 300};
    db.push_back(newBook);
    EXPECT_EQ(4, db.size());

    Book newBook2{"Foundation", "Asimov", 1951, Genre::SciFi, 4.7, 250};
    db.push_back(std::move(newBook2));
    EXPECT_EQ(5, db.size());
}

TEST_F(BookDatabaseTest, EmplaceBack) {
    auto &book = db.emplace_back("Dune", "Herbert", 1965, Genre::SciFi, 4.9, 300);
    EXPECT_EQ(4, db.size());
    EXPECT_EQ("Herbert", book.author);
    EXPECT_EQ("Dune", book.title);
}

TEST_F(BookDatabaseTest, Clear) {
    EXPECT_FALSE(db.empty());
    db.clear();
    EXPECT_TRUE(db.empty());
    EXPECT_EQ(0, db.size());
}

TEST_F(BookDatabaseTest, Iterators) {
    EXPECT_EQ(3, std::distance(db.begin(), db.end()));
    EXPECT_EQ(3, std::distance(db.cbegin(), db.cend()));
}

TEST_F(BookDatabaseTest, GetBooks) {
    auto books = db.get_books();
    EXPECT_EQ(3, books.size());

    auto &book = books[0].get();
    EXPECT_EQ("The Hobbit", book.title);
}

TEST_F(BookDatabaseTest, GetAuthors) {
    auto authors = db.get_authors();
    EXPECT_EQ(3, authors.size());
}

// Тесты для фильтров
class FilterTest : public Test {
protected:
    void SetUp() override {
        books.push_back({"The Hobbit", "Tolkien", 1937, Genre::Fiction, 4.5, 100});
        books.push_back({"1984", "Orwell", 1949, Genre::Fiction, 4.8, 200});
        books.push_back({"Brief History", "Hawking", 1988, Genre::NonFiction, 4.6, 150});
        books.push_back({"Dune", "Herbert", 1965, Genre::SciFi, 4.9, 300});
    }

    std::vector<Book> books;
};

TEST_F(FilterTest, YearBetween) {
    auto filter = YearBetween(1940, 1970);

    auto filtered = filterBooks(books.begin(), books.end(), filter);
    EXPECT_EQ(2, filtered.size());

    for (const auto &b : filtered) {
        EXPECT_GE(b.get().year, 1940);
        EXPECT_LE(b.get().year, 1970);
    }
}

TEST_F(FilterTest, RatingAbove) {
    auto filter = RatingAbove(4.7);

    auto filtered = filterBooks(books.begin(), books.end(), filter);
    EXPECT_EQ(2, filtered.size());  // 1984 (4.8) и Dune (4.9)

    for (const auto &b : filtered) {
        EXPECT_GE(b.get().rating, 4.7);
    }
}

TEST_F(FilterTest, GenreIs) {
    auto filter = GenreIs(Genre::Fiction);

    auto filtered = filterBooks(books.begin(), books.end(), filter);
    EXPECT_EQ(2, filtered.size());  // The Hobbit и 1984

    for (const auto &b : filtered) {
        EXPECT_EQ(Genre::Fiction, b.get().genre);
    }
}

TEST_F(FilterTest, AllOf) {
    auto filter = all_of(YearBetween(1900, 1940), GenreIs(Genre::Fiction), RatingAbove(4.4));

    auto filtered = filterBooks(books.begin(), books.end(), filter);
    EXPECT_EQ(1, filtered.size());  // Только The Hobbit

    EXPECT_EQ("The Hobbit", filtered[0].get().title);
}

TEST_F(FilterTest, AnyOf) {
    auto filter = any_of(GenreIs(Genre::SciFi), GenreIs(Genre::NonFiction));

    auto filtered = filterBooks(books.begin(), books.end(), filter);
    EXPECT_EQ(2, filtered.size());  // Brief History и Dune
}

TEST_F(FilterTest, CombinationFilters) {
    // Книги фантастики с рейтингом выше 4.7
    auto filter = all_of(GenreIs(Genre::Fiction), RatingAbove(4.7));

    auto filtered = filterBooks(books.begin(), books.end(), filter);
    EXPECT_EQ(1, filtered.size());  // Только 1984
    EXPECT_EQ("Orwell", filtered[0].get().author);
}

// Тесты для статистических функций
class StatisticsTest : public Test {
protected:
    void SetUp() override {
        db.push_back({"The Hobbit", "Tolkien", 1937, Genre::Fiction, 4.5, 100});
        db.push_back({"1984", "Orwell", 1949, Genre::Fiction, 4.8, 200});
        db.push_back({"Animal Farm", "Orwell", 1945, Genre::Fiction, 4.7, 180});
        db.push_back({"Brief History", "Hawking", 1988, Genre::NonFiction, 4.6, 150});
        db.push_back({"Dune", "Herbert", 1965, Genre::SciFi, 4.9, 300});
        db.push_back({"Foundation", "Asimov", 1951, Genre::SciFi, 4.7, 250});
    }

    BookDatabase<> db;
};

TEST_F(StatisticsTest, BuildAuthorHistogramFlat) {
    auto hist = buildAuthorHistogramFlat(db);

    EXPECT_EQ(5, hist.size());  // 5 разных авторов
    EXPECT_EQ(2, hist["Orwell"]);
    EXPECT_EQ(1, hist["Tolkien"]);
    EXPECT_EQ(1, hist["Hawking"]);
    EXPECT_EQ(1, hist["Herbert"]);
    EXPECT_EQ(1, hist["Asimov"]);
}

TEST_F(StatisticsTest, BuildAuthorHistogramTransparentCompare) {
    auto hist = buildAuthorHistogramFlat(db, TransparentStringLess{});

    EXPECT_EQ(5, hist.size());
    EXPECT_EQ(2, hist["Orwell"]);

    // Проверка прозрачного поиска
    std::string author = "Orwell";
    EXPECT_EQ(2, hist[author]);
}

TEST_F(StatisticsTest, CalculateAverageRating) {
    double avg = calculateAverageRating(db);
    EXPECT_DOUBLE_EQ(4.7, avg);
}

TEST_F(StatisticsTest, CalculateAverageRatingEmpty) {
    BookDatabase<> empty_db;
    EXPECT_DOUBLE_EQ(0, calculateAverageRating(empty_db));
}

TEST_F(StatisticsTest, CalculateGenreRatings) {
    auto ratings = calculateGenreRatings(db);

    EXPECT_EQ(3, ratings.size());

    EXPECT_NEAR(4.6667, ratings[Genre::Fiction], 0.001);

    EXPECT_DOUBLE_EQ(4.6, ratings[Genre::NonFiction]);

    EXPECT_DOUBLE_EQ(4.8, ratings[Genre::SciFi]);
}

TEST_F(StatisticsTest, SampleRandomBooks) {
    auto sampled = sampleRandomBooks(db, 3);
    EXPECT_EQ(3, sampled.size());

    for (const auto &book : sampled) {
        bool found = false;
        for (const auto &b : db.get_books()) {
            if (b.get().title == book.get().title) {
                found = true;
                break;
            }
        }
        EXPECT_TRUE(found);
    }
}

TEST_F(StatisticsTest, SampleRandomBooksEmpty) {
    BookDatabase<> empty_db;
    auto sampled = sampleRandomBooks(empty_db, 5);
    EXPECT_TRUE(sampled.empty());
}

TEST_F(StatisticsTest, SampleRandomBooksZero) {
    auto sampled = sampleRandomBooks(db, 0);
    EXPECT_TRUE(sampled.empty());
}

TEST_F(StatisticsTest, GetTopNByRating) {
    using comp::GreaterByRating;

    auto top3 = getTopNBy(db, 3, GreaterByRating{});
    EXPECT_EQ(3, top3.size());

    EXPECT_GE(top3[0].get().rating, top3[1].get().rating);
    EXPECT_GE(top3[1].get().rating, top3[2].get().rating);

    EXPECT_EQ("Dune", top3[0].get().title);
}

TEST_F(StatisticsTest, GetTopNByYear) {
    using comp::GreaterByYear;

    auto top3 = getTopNBy(db, 3, GreaterByYear{});
    EXPECT_EQ(3, top3.size());

    EXPECT_EQ("Brief History", top3[0].get().title);
}

TEST_F(StatisticsTest, GetTopNMoreThanSize) {
    using comp::GreaterByRating;

    auto all = getTopNBy(db, 10, GreaterByRating{});
    EXPECT_EQ(6, all.size());  // Все книги
}

TEST_F(StatisticsTest, GetTopNZero) {
    using comp::GreaterByRating;

    auto empty = getTopNBy(db, 0, GreaterByRating{});
    EXPECT_TRUE(empty.empty());
}

// Тесты для компараторов
TEST(ComparatorsTest, LessByAuthor) {
    Book b1{"Title1", "Adams", 2000, Genre::Fiction, 4.0, 100};
    Book b2{"Title2", "Zelazny", 2000, Genre::Fiction, 4.0, 100};

    comp::LessByAuthor cmp;
    EXPECT_TRUE(cmp(b1, b2));
    EXPECT_FALSE(cmp(b2, b1));
}

TEST(ComparatorsTest, GreaterByRating) {
    Book b1{"Title1", "Author", 2000, Genre::Fiction, 4.5, 100};
    Book b2{"Title2", "Author", 2000, Genre::Fiction, 4.0, 100};

    comp::GreaterByRating cmp;
    EXPECT_TRUE(cmp(b1, b2));
    EXPECT_FALSE(cmp(b2, b1));
}

// Тесты производительности
class PerformanceTest : public Test {
protected:
    void SetUp() override {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> yearDist(1900, 2020);
        std::uniform_real_distribution<> ratingDist(0.0, 5.0);
        std::uniform_int_distribution<> readDist(0, 1000);

        std::vector<std::string> authors = {"Tolkien", "Orwell", "Herbert", "Asimov", "Hawking"};
        std::vector<std::string> titles = {"Book1", "Book2", "Book3", "Book4", "Book5"};
        std::vector<Genre> genres = {Genre::Fiction, Genre::SciFi, Genre::NonFiction};

        for (int i = 0; i < LARGE_SIZE; ++i) {
            large_db.push_back(
                {titles[i % 5], authors[i % 5], yearDist(gen), genres[i % 3], ratingDist(gen), readDist(gen)});
        }
    }

    const int LARGE_SIZE = 100000;
    BookDatabase<> large_db;
};

TEST_F(PerformanceTest, FilterLargeDataset) {
    auto filter = all_of(YearBetween(1950, 2000), RatingAbove(4.0));

    auto start = std::chrono::high_resolution_clock::now();

    auto filtered = filterBooks(large_db.begin(), large_db.end(), filter);

    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

    std::cout << "Filtered " << filtered.size() << " books in " << duration.count() << " ms" << std::endl;
    EXPECT_GT(duration.count(), 0);  // Просто проверка что время измерено
}

TEST_F(PerformanceTest, BuildHistogramLargeDataset) {
    auto start = std::chrono::high_resolution_clock::now();

    auto hist = buildAuthorHistogramFlat(large_db);

    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

    std::cout << "Built histogram in " << duration.count() << " ms" << std::endl;
    EXPECT_GT(hist.size(), 0);
}

TEST_F(PerformanceTest, CalculateGenreRatingsLargeDataset) {
    auto start = std::chrono::high_resolution_clock::now();

    auto ratings = calculateGenreRatings(large_db);

    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

    std::cout << "Calculated genre ratings in " << duration.count() << " ms" << std::endl;
    EXPECT_EQ(3, ratings.size());
}

TEST_F(PerformanceTest, GetTopNLargeDataset) {
    using comp::GreaterByRating;

    auto start = std::chrono::high_resolution_clock::now();

    auto top10 = getTopNBy(large_db, 10, GreaterByRating{});

    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

    std::cout << "Got top 10 in " << duration.count() << " ms" << std::endl;
    EXPECT_EQ(10, top10.size());
}

TEST(HeterogeneousLookupTest, TransparentStringLess) {
    TransparentStringLess cmp;

    EXPECT_TRUE(cmp("abc", "def"));
    EXPECT_FALSE(cmp("def", "abc"));
    EXPECT_TRUE(cmp("abc", std::string("def")));
    EXPECT_TRUE(cmp(std::string("abc"), "def"));

    std::string_view sv1 = "abc";
    std::string_view sv2 = "def";
    EXPECT_TRUE(cmp(sv1, sv2));
}

TEST(HeterogeneousLookupTest, TransparentStringEqual) {
    TransparentStringEqual eq;

    EXPECT_TRUE(eq("abc", "abc"));
    EXPECT_FALSE(eq("abc", "def"));
    EXPECT_TRUE(eq("abc", std::string("abc")));
    EXPECT_TRUE(eq(std::string("abc"), "abc"));

    std::string_view sv = "abc";
    EXPECT_TRUE(eq(sv, "abc"));
}

TEST(HeterogeneousLookupTest, TransparentStringHash) {
    TransparentStringHash hash;

    std::string s = "abc";
    std::string_view sv = "abc";
    const char *cs = "abc";

    EXPECT_EQ(hash(s), hash(sv));
    EXPECT_EQ(hash(s), hash(cs));
}
