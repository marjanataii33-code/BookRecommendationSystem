
// CPP program to implement hashing with chaining
#include<iostream>
#include "code.hpp"

#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>

using namespace std;


// Convert text to lowercase
string BookManager::toLower(const string& value) {
    string result = value;

    transform(result.begin(), result.end(), result.begin(),
        [](unsigned char c) {
            return tolower(c);
        });

    return result;
}


// Check if a book has valid information
bool BookManager::isValidBook(const Book& book) {
    return book.id > 0 &&
           !book.title.empty() &&
           !book.author.empty() &&
           !book.genre.empty() &&
           book.rating >= 0.0 &&
           book.rating <= 5.0;
}


// Read one book from a CSV row
bool BookManager::readBookFromCSV(const string& line, Book& book) {
    stringstream stream(line);

    string idText;
    string ratingText;

    if (!getline(stream, idText, ',') ||
        !getline(stream, book.title, ',') ||
        !getline(stream, book.author, ',') ||
        !getline(stream, book.genre, ',') ||
        !getline(stream, ratingText)) {
        return false;
    }

    try {
        book.id = stoi(idText);
        book.rating = stod(ratingText);
    }
    catch (...) {
        return false;
    }

    return isValidBook(book);
}


// Load books from the CSV file
bool BookManager::LoadFromCSV(const string& filename) {
    ifstream file(filename);

    if (!file.is_open()) {
        return false;
    }

    vector<Book> loadedBooks;
    string line;

    // Skip the header row
    getline(file, line);

    while (getline(file, line)) {
        Book book;

        if (readBookFromCSV(line, book)) {
            loadedBooks.push_back(book);
        }
    }

    books = loadedBooks;

    return true;
}


// Save books to the CSV file
bool BookManager::SaveToCSV(const string& filename) const {
    ofstream file(filename);

    if (!file.is_open()) {
        return false;
    }

    file << "id,title,author,genre,rating\n";

    for (const Book& book : books) {
        file << book.id << ","
             << book.title << ","
             << book.author << ","
             << book.genre << ","
             << book.rating << "\n";
    }

    return file.good();
}


// Return all books
const vector<Book>& BookManager::getBooks() const {
    return books;
}


// Add a new book
bool BookManager::AddBook(const Book& book) {
    if (!isValidBook(book)) {
        return false;
    }

    // Prevent duplicate IDs
    for (const Book& existing : books) {
        if (existing.id == book.id) {
            return false;
        }
    }

    books.push_back(book);

    return true;
}


// Delete a book using its ID
bool BookManager::DeleteBook(int id) {
    size_t oldSize = books.size();

    books.erase(
        remove_if(books.begin(), books.end(),
            [id](const Book& book) {
                return book.id == id;
            }),
        books.end()
    );

    return books.size() < oldSize;
}


// Search for a book by title
const Book* BookManager::SearchByTitle(const string& title) const {
    string searchTitle = toLower(title);

    for (const Book& book : books) {
        if (toLower(book.title).find(searchTitle) != string::npos) {
            return &book;
        }
    }

    return nullptr;
}


// Filter books by genre
vector<Book> BookManager::FilterByGenre(const string& genre) const {
    vector<Book> results;

    for (const Book& book : books) {
        if (toLower(book.genre) == toLower(genre)) {
            results.push_back(book);
        }
    }

    return results;
}


// Recommend books by genre, highest rating first
vector<Book> BookManager::RecommendByGenre(const string& genre) const {
    vector<Book> recommendations = FilterByGenre(genre);

    sort(recommendations.begin(), recommendations.end(),
        [](const Book& a, const Book& b) {
            return a.rating > b.rating;
        });

    return recommendations;
}
