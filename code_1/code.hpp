
#ifndef CODE_HPP
#define CODE_HPP

#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Stores information about one book
struct Book {
    int id;
    string title;
    string author;
    string genre;
    double rating;
};

// Manages the book collection
class BookManager {
public:
    bool LoadFromCSV(const string& filename);
    bool SaveToCSV(const string& filename) const;

    const vector<Book>& getBooks() const;

    bool AddBook(const Book& book);
    bool DeleteBook(int id);

    const Book* SearchByTitle(const string& title) const;

    vector<Book> FilterByGenre(const string& genre) const;
    vector<Book> RecommendByGenre(const string& genre) const;

private:
    vector<Book> books;

    static string toLower(const string& value);
    static bool isValidBook(const Book& book);
    static bool readBookFromCSV(const string& line, Book& book);
};

#endif
