// Library Manager
// Keeps a small list of books, lets the user borrow and return them,
// and saves the list to a text file.

#include <cctype>
#include <exception>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

const string DATA_FILE = "books.txt";

struct Book {
    int id;
    string title;
    string author;
    bool available;
};

vector<Book> books;

// Reads a whole number inside [low, high]. Returns false at end of input.
bool readInt(const string &prompt, int low, int high, int &value) {
    string line;
    while (true) {
        cout << prompt;
        if (!getline(cin, line)) {
            return false;
        }
        if (line.empty()) {
            continue;
        }
        try {
            size_t used = 0;
            int parsed = stoi(line, &used);
            if (used == line.size() && parsed >= low && parsed <= high) {
                value = parsed;
                return true;
            }
        } catch (const exception &) {
            // reported below
        }
        cout << "  Invalid input: enter a whole number from " << low
             << " to " << high << ".\n";
    }
}

// Reads a line that cannot be empty.
bool readText(const string &prompt, string &value) {
    while (true) {
        cout << prompt;
        if (!getline(cin, value)) {
            return false;
        }
        if (!value.empty()) {
            return true;
        }
        cout << "  This field cannot be empty.\n";
    }
}

string toLower(string text) {
    for (char &c : text) {
        c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    }
    return text;
}

// Position of the book with this ID, or -1 when there is none.
int findById(int id) {
    for (size_t i = 0; i < books.size(); ++i) {
        if (books[i].id == id) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

void printHeader() {
    cout << left << setw(6) << "ID" << setw(30) << "Title" << setw(22) << "Author"
         << setw(12) << "Status" << "\n";
    cout << string(70, '-') << "\n";
}

void printBook(const Book &book) {
    cout << left << setw(6) << book.id << setw(30) << book.title
         << setw(22) << book.author
         << setw(12) << (book.available ? "available" : "borrowed") << "\n";
}

void showAll() {
    if (books.empty()) {
        cout << "The library is empty.\n";
        return;
    }
    printHeader();
    for (const Book &book : books) {
        printBook(book);
    }
    cout << "\n" << books.size() << " book(s).\n";
}

void addBook() {
    Book book;
    cout << "\nNew book\n";
    if (!readInt("  ID: ", 1, 999999, book.id)) {
        return;
    }
    if (findById(book.id) != -1) {
        cout << "  A book with this ID already exists.\n";
        return;
    }
    if (!readText("  Title: ", book.title)) {
        return;
    }
    if (book.title.find('|') != string::npos) {
        cout << "  The title cannot contain the '|' character.\n";
        return;
    }
    if (!readText("  Author: ", book.author)) {
        return;
    }
    if (book.author.find('|') != string::npos) {
        cout << "  The author cannot contain the '|' character.\n";
        return;
    }
    book.available = true;
    books.push_back(book);
    cout << "  Book added.\n";
}

void borrowBook() {
    if (books.empty()) {
        cout << "The library is empty.\n";
        return;
    }
    int id = 0;
    if (!readInt("  ID of the book to borrow: ", 1, 999999, id)) {
        return;
    }
    int index = findById(id);
    if (index == -1) {
        cout << "  No book with this ID.\n";
        return;
    }
    if (!books[index].available) {
        cout << "  That book is already borrowed.\n";
        return;
    }
    books[index].available = false;
    cout << "  Borrowed: " << books[index].title << "\n";
}

void returnBook() {
    if (books.empty()) {
        cout << "The library is empty.\n";
        return;
    }
    int id = 0;
    if (!readInt("  ID of the book to return: ", 1, 999999, id)) {
        return;
    }
    int index = findById(id);
    if (index == -1) {
        cout << "  No book with this ID.\n";
        return;
    }
    if (books[index].available) {
        cout << "  That book is already in the library.\n";
        return;
    }
    books[index].available = true;
    cout << "  Returned: " << books[index].title << "\n";
}

void searchByTitle() {
    if (books.empty()) {
        cout << "The library is empty.\n";
        return;
    }
    string text;
    if (!readText("  Title contains: ", text)) {
        return;
    }

    string needle = toLower(text);
    int found = 0;
    for (const Book &book : books) {
        if (toLower(book.title).find(needle) != string::npos) {
            if (found == 0) {
                printHeader();
            }
            printBook(book);
            ++found;
        }
    }
    cout << "\n" << found << " match(es).\n";
}

void saveToFile() {
    ofstream out(DATA_FILE);
    if (!out) {
        cout << "Could not open " << DATA_FILE << " for writing.\n";
        return;
    }
    for (const Book &book : books) {
        out << book.id << '|' << book.title << '|' << book.author << '|'
            << (book.available ? 1 : 0) << "\n";
    }
    out.close();
    cout << "Saved " << books.size() << " book(s) to " << DATA_FILE << ".\n";
}

void loadFromFile() {
    ifstream in(DATA_FILE);
    if (!in) {
        cout << "No saved file yet (" << DATA_FILE << "), starting with an empty library.\n";
        return;
    }

    vector<Book> loaded;
    string line;
    while (getline(in, line)) {
        if (line.empty()) {
            continue;
        }
        size_t first = line.find('|');
        size_t second = (first == string::npos) ? string::npos : line.find('|', first + 1);
        size_t third = (second == string::npos) ? string::npos : line.find('|', second + 1);
        if (first == string::npos || second == string::npos || third == string::npos) {
            continue; // skip a damaged line instead of crashing
        }
        try {
            Book book;
            book.id = stoi(line.substr(0, first));
            book.title = line.substr(first + 1, second - first - 1);
            book.author = line.substr(second + 1, third - second - 1);
            book.available = (stoi(line.substr(third + 1)) != 0);
            loaded.push_back(book);
        } catch (const exception &) {
            continue; // skip a line with a bad number
        }
    }

    books = loaded;
    cout << "Loaded " << books.size() << " book(s) from " << DATA_FILE << ".\n";
}

int main() {
    cout << "Library Manager\n";
    cout << "===============\n\n";
    loadFromFile();

    bool running = true;
    while (running) {
        cout << "\n1) Add book\n"
             << "2) Borrow book\n"
             << "3) Return book\n"
             << "4) Search by title\n"
             << "5) Show all books\n"
             << "6) Save to file\n"
             << "0) Exit\n";
        int choice = -1;
        if (!readInt("Choice: ", 0, 6, choice)) {
            break;
        }
        switch (choice) {
            case 1:
                addBook();
                break;
            case 2:
                borrowBook();
                break;
            case 3:
                returnBook();
                break;
            case 4:
                searchByTitle();
                break;
            case 5:
                showAll();
                break;
            case 6:
                saveToFile();
                break;
            case 0:
                saveToFile();
                running = false;
                break;
            default:
                break;
        }
    }

    cout << "Bye.\n";
    return 0;
}
