# Library Manager

A small console program in C++ that keeps a list of books, lets you borrow and return them, and saves the list to a text file.

## What it does

- Loads the saved list from `books.txt` when it starts.
- Menu:
  - `1` add a book (ID, title, author)
  - `2` borrow a book by ID
  - `3` return a book by ID
  - `4` search by part of the title
  - `5` show all books
  - `6` save the list to `books.txt`
  - `0` save and exit
- Keeps the state of every book (available or borrowed) and refuses to borrow a book that is already out.
- Checks the input: the ID must be positive and unique, and the title and author cannot be empty.

## How to build and run

You need a C++ compiler. With g++:

```bash
g++ -std=c++17 main.cpp -o library
./library
```

The file `books.txt` is created in the folder you run the program from.

## File format

One book per line, fields separated by `|`, and `1` / `0` for available or borrowed:

```
1|Clean Code|Robert C. Martin|1
2|The C++ Programming Language|Bjarne Stroustrup|0
```

A damaged line is skipped when the file is read.

## What I learned

- A `struct` with a `bool` field is a simple way to keep the state of an item.
- Splitting the actions into functions (`addBook`, `borrowBook`, `returnBook`, `searchByTitle`) keeps the menu loop small.
- Case-insensitive search with `tolower`, and checking the current state before changing it (a borrowed book cannot be borrowed again).
- Saving and loading with `ofstream` / `ifstream`, and skipping bad lines instead of crashing.

## Interview question

**The shelf is a file, not a database. How do you find a book without scanning everything?**

With a few hundred books, a linear scan is fine and the simplest thing that works. If the list grew, the first change would be to keep it sorted by ID and binary-search it, and the second would be an index file mapping ID to byte offset so a lookup does not read the whole shelf.

