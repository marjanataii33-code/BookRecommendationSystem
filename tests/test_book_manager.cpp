#include <gtest/gtest.h>
#include "../code_1/code.hpp"
#include <fstream>
#include <cstdio>
TEST(BookManagerTest, AddBookSuccessfully) {
    BookManager manager;

    Book book = {
        1,
        "The Kite Runner",
        "Khaled Hosseini",
        "Fiction",
        4.8
    };

    EXPECT_TRUE(manager.AddBook(book));
    EXPECT_EQ(manager.getBooks().size(), 1);
    EXPECT_EQ(manager.getBooks()[0].title, "The Kite Runner");
}
TEST(BookManagerTest, RejectsDuplicateBookID) {
    BookManager manager;

    Book first = {1, "The Kite Runner", "Khaled Hosseini", "Fiction", 4.8};
    Book second = {1, "The Alchemist", "Paulo Coelho", "Fantasy", 4.5};

    EXPECT_TRUE(manager.AddBook(first));
    EXPECT_FALSE(manager.AddBook(second));
    EXPECT_EQ(manager.getBooks().size(), 1);
}
TEST(BookManagerTest, DeletesExistingBook) {
    BookManager manager;

    Book book = {1, "The Kite Runner", "Khaled Hosseini", "Fiction", 4.8};

    manager.AddBook(book);

    EXPECT_TRUE(manager.DeleteBook(1));
    EXPECT_TRUE(manager.getBooks().empty());
}
TEST(BookManagerTest, FindsBookByTitle) {
    BookManager manager;

    Book book = {1, "The Kite Runner", "Khaled Hosseini", "Fiction", 4.8};
    manager.AddBook(book);

    const Book* found = manager.SearchByTitle("Kite Runner");

    ASSERT_NE(found, nullptr);
    EXPECT_EQ(found->title, "The Kite Runner");
}
TEST(BookManagerTest, FiltersBooksByGenre) {
    BookManager manager;

    Book first = {1, "The Kite Runner", "Khaled Hosseini", "Fiction", 4.8};
    Book second = {2, "The Alchemist", "Paulo Coelho", "Fantasy", 4.5};

    manager.AddBook(first);
    manager.AddBook(second);

    vector<Book> results = manager.FilterByGenre("Fantasy");

    ASSERT_EQ(results.size(), 1);
    EXPECT_EQ(results[0].title, "The Alchemist");
}
TEST(BookManagerTest, RecommendsBooksByHighestRating) {
    BookManager manager;

    Book first = {1, "The Alchemist", "Paulo Coelho", "Fantasy", 4.5};
    Book second = {2, "The Hobbit", "J R R Tolkien", "Fantasy", 4.8};
    Book third = {3, "The Secret Garden", "Frances Hodgson Burnett", "Fantasy", 4.3};

    manager.AddBook(first);
    manager.AddBook(second);
    manager.AddBook(third);

    vector<Book> results = manager.RecommendByGenre("Fantasy");

    ASSERT_EQ(results.size(), 3);
    EXPECT_EQ(results[0].title, "The Hobbit");
    EXPECT_EQ(results[1].title, "The Alchemist");
    EXPECT_EQ(results[2].title, "The Secret Garden");
}
TEST(BookManagerTest, LoadsBooksFromCSV) {
    BookManager manager;
    string filename = "test_books.csv";

    ofstream file(filename);
    file << "id,title,author,genre,rating\n";
    file << "1,The Kite Runner,Khaled Hosseini,Fiction,4.8\n";
    file << "2,The Alchemist,Paulo Coelho,Fantasy,4.5\n";
    file.close();

    EXPECT_TRUE(manager.LoadFromCSV(filename));
    ASSERT_EQ(manager.getBooks().size(), 2);
    EXPECT_EQ(manager.getBooks()[0].title, "The Kite Runner");
    EXPECT_EQ(manager.getBooks()[1].title, "The Alchemist");

    std::remove(filename.c_str());
}
