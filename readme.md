# Book Recommendation System

### CSCI 2270 – Data Structures Final Project

## About the Project

This project is a Book Recommendation System made using C++. The goal is to create a program where users can manage a collection of books and find books they might be interested in reading.

Users can search for books, filter by genre, get recommendations, add new books, and delete books.

## Features

The program allows users to:

1. View all books in the collection.
2. Search for a book by its title.
3. Filter books by genre.
4. Get book recommendations based on genre and rating.
5. Add new books to the collection.
6. Delete books using their ID.
7. Save changes to the book collection.

## Technical Information

- Programming Language: C++
- Data Structure: vector<Book>
- File Type: CSV
- Testing: Google Test
- Build System: CMake

## Project Files

- app_1/ – Contains the main program and menu.
- code_1/ – Contains the Book structure and BookManager functions.
- tests/ – Contains the test cases.
- data/ – Contains the CSV file with the book collection.
- docs/ – Contains the project documentation.

## How to Compile

Open the terminal in the project folder and run:

bash
cmake -S . -B build
cmake --build build


## How to Run the Program

After compiling, run:

bash
./build/run_app_1


This will open the menu where users can choose what they want to do.

## How to Run the Tests

Run the following command:

bash
./build/run_tests --gtest_filter=BookManagerTest.*


There are seven tests that check the main functions of the program, including adding, deleting, searching, filtering, recommending, and loading books.

## Book Data

The book collection is stored in data/books.csv. Each book includes an ID, title, author, genre, and rating. The program loads the books when it starts. Changes made during the program can be saved to a CSV file using the save functionality.
