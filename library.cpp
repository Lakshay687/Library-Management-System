// Library Management System - beginner-friendly C++ console version
// Compile: g++ library.cpp -o library
// Run: ./library (Windows: library.exe)
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
using namespace std;
void saveBooks();

struct Book {
    int id;
    string name, author, category, status, student;
};

vector<Book> books;

void loadBooks() {
    ifstream file("books.txt");
    Book b;
    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string id;
        getline(ss, id, '|');
        if (id.empty()) continue;
        b.id = stoi(id);
        getline(ss, b.name, '|');
        getline(ss, b.author, '|');
        getline(ss, b.category, '|');
        getline(ss, b.status, '|');
        getline(ss, b.student, '|');
        books.push_back(b);
    }
    if (books.empty()) {
        books.push_back({101, "C++ Programming", "Bjarne Stroustrup", "Programming", "Available", ""});
        books.push_back({102, "Data Structures", "Seymour Lipschutz", "Computer Science", "Available", ""});
        books.push_back({103, "Operating System", "Abraham Silberschatz", "Computer Science", "Issued", "Rahul Sharma"});
        saveBooks();
    }
}

void saveBooks() {
    ofstream file("books.txt");
    for (const Book &b : books)
        file << b.id << '|' << b.name << '|' << b.author << '|'
             << b.category << '|' << b.status << '|' << b.student << "|\n";
}

int findBook(int id) {
    for (int i = 0; i < (int)books.size(); i++)
        if (books[i].id == id) return i;
    return -1;
}

void addBook() {
    Book b;
    cout << "Book ID: "; cin >> b.id;
    if (findBook(b.id) != -1) { cout << "This ID already exists.\n"; return; }
    cin.ignore();
    cout << "Book name: "; getline(cin, b.name);
    cout << "Author: "; getline(cin, b.author);
    cout << "Category: "; getline(cin, b.category);
    b.status = "Available"; b.student = "";
    books.push_back(b); saveBooks();
    cout << "Book added successfully.\n";
}

void displayBooks() {
    cout << "\nID\tBook\t\tAuthor\t\tStatus\n";
    cout << "-------------------------------------------------------------\n";
    for (const Book &b : books)
        cout << b.id << "\t" << b.name << "\t" << b.author << "\t" << b.status << "\n";
}

void searchBook() {
    int id; cout << "Enter Book ID: "; cin >> id;
    int i = findBook(id);
    if (i == -1) { cout << "Book not found.\n"; return; }
    Book b = books[i];
    cout << "Name: " << b.name << "\nAuthor: " << b.author
         << "\nCategory: " << b.category << "\nStatus: " << b.status << "\n";
}

void issueBook() {
    int id; cout << "Enter Book ID: "; cin >> id;
    int i = findBook(id);
    if (i == -1) { cout << "Book not found.\n"; return; }
    if (books[i].status == "Issued") { cout << "Book is already issued.\n"; return; }
    cin.ignore();
    cout << "Student name: "; getline(cin, books[i].student);
    books[i].status = "Issued"; saveBooks();
    cout << "Book issued successfully.\n";
}

void returnBook() {
    int id; cout << "Enter Book ID: "; cin >> id;
    int i = findBook(id);
    if (i == -1) { cout << "Book not found.\n"; return; }
    if (books[i].status == "Available") { cout << "Book is already available.\n"; return; }
    books[i].status = "Available"; books[i].student = ""; saveBooks();
    cout << "Book returned successfully.\n";
}

void deleteBook() {
    int id; cout << "Enter Book ID to remove: "; cin >> id;
    int i = findBook(id);
    if (i == -1) { cout << "Book not found.\n"; return; }
    books.erase(books.begin() + i); saveBooks();
    cout << "Book removed successfully.\n";
}

int main() {
    loadBooks();
    int choice;
    do {
        cout << "\n====================================\n";
        cout << "      LIBRARY MANAGEMENT SYSTEM\n";
        cout << "====================================\n";
        cout << "1. Add Book\n2. Display All Books\n3. Search Book\n";
        cout << "4. Issue Book\n5. Return Book\n6. Delete Book\n7. Exit\n";
        cout << "Enter your choice: ";
        if (!(cin >> choice)) { cin.clear(); cin.ignore(10000, '\\n'); choice = 0; }
        switch (choice) {
            case 1: addBook(); break;
            case 2: displayBooks(); break;
            case 3: searchBook(); break;
            case 4: issueBook(); break;
            case 5: returnBook(); break;
            case 6: deleteBook(); break;
            case 7: cout << "Thank you for using the library system!\n"; break;
            default: cout << "Invalid choice. Please select 1-7.\n";
        }
    } while (choice != 7);
    return 0;
}
