#include <iostream>
#include <limits>
#include "code.hpp"

using namespace std;


// Display information about a book
void displayBook(const Book& book) {
    cout << "\n--------------------------\n";
    cout << "Book ID: " << book.id << endl;
    cout << "Title: " << book.title << endl;
    cout << "Author: " << book.author << endl;
    cout << "Genre: " << book.genre << endl;
    cout << "Rating: " << book.rating << "/5" << endl;
    cout << "--------------------------\n";
}


int main() {
    BookManager manager;

    // Load the existing book collection
    if (!manager.LoadFromCSV("data/books.csv")) {
        cout << "Unable to load books.csv\n";
        return 1;
    }

    int choice;

    do {
        cout << "\n===== BOOK RECOMMENDATION SYSTEM =====\n";
        cout << "1. View all books\n";
        cout << "2. Search for a book\n";
        cout << "3. Filter books by genre\n";
        cout << "4. Get recommendations\n";
        cout << "5. Add a new book\n";
        cout << "6. Delete a book\n";
        cout << "0. Exit\n";

        cout << "\nEnter your choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Please enter a valid number.\n";
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');


        // View all books
        if (choice == 1) {
            for (const Book& book : manager.getBooks()) {
                displayBook(book);
            }
        }


        // Search for a book
        else if (choice == 2) {
            string title;

            cout << "Enter book title: ";
            getline(cin, title);

            const Book* result = manager.SearchByTitle(title);

            if (result != nullptr) {
                displayBook(*result);
            }
            else {
                cout << "Book not found.\n";
            }
        }


        // Filter books or get recommendations
        else if (choice == 3 || choice == 4) {
            string genre;

            cout << "Enter genre: ";
            getline(cin, genre);

            vector<Book> results;

            if (choice == 3) {
                results = manager.FilterByGenre(genre);
            }
            else {
                results = manager.RecommendByGenre(genre);
            }

            if (results.empty()) {
                cout << "No books found.\n";
            }
            else {
                for (const Book& book : results) {
                    displayBook(book);
                }
            }
        }


        // Add a new book
        else if (choice == 5) {
            Book book;

            cout << "Enter book ID: ";

            if (!(cin >> book.id)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid ID.\n";
                continue;
            }

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Enter title: ";
            getline(cin, book.title);

            cout << "Enter author: ";
            getline(cin, book.author);

            cout << "Enter genre: ";
            getline(cin, book.genre);

            cout << "Enter rating (0-5): ";

            if (!(cin >> book.rating)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid rating.\n";
                continue;
            }

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (manager.AddBook(book)) {
                if (manager.SaveToCSV("data/books.csv")) {
                    cout << "Book added successfully!\n";
                }
                else {
                    cout << "Book added, but saving failed.\n";
                }
            }
            else {
                cout << "Invalid information or duplicate book ID.\n";
            }
        }


        // Delete a book
        else if (choice == 6) {
            int id;

            cout << "Enter book ID: ";

            if (!(cin >> id)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid ID.\n";
                continue;
            }

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (manager.DeleteBook(id)) {
                if (manager.SaveToCSV("data/books.csv")) {
                    cout << "Book deleted successfully!\n";
                }
                else {
                    cout << "Book deleted, but saving failed.\n";
                }
            }
            else {
                cout << "Book not found.\n";
            }
        }


        // Exit the program
        else if (choice == 0) {
            cout << "Thank you for using the Book Recommendation System!\n";
        }

        else {
            cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 0);

    return 0;
}
