# Technical Information

## Book Recommendation System

### Programming Language
C++

### Data Structure
The program uses a `vector<Book>` to store the books. Each book has an ID, title, author, genre, and rating. A vector makes it easier to keep track of the books and add or remove them.

### File Handling
Book information is stored in a CSV file. The program reads the books when it starts and saves changes when books are added or deleted.

### Main Functions
The `BookManager` class handles the main features of the program:
- Viewing all books
- Searching for a book by title
- Filtering books by genre
- Getting recommendations based on genre and rating
- Adding new books
- Deleting books

### Testing
Google Test is used to check that the main functions work properly. There are seven tests covering adding books, rejecting duplicate IDs, deleting books, searching, filtering, recommendations, and loading books from a CSV file.

### Code Organization
The project is separated into different files and folders to keep the main program, BookManager code, tests, and book data organized.
