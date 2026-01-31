#include <iostream>
#include <fstream>
using namespace std;

struct Library {
    string name;
    string author;
    string title;
    int number;
    bool issued;
};

Library books[200];
int totalBooks = 0;

// ---------- FUNCTION DECLARATIONS ----------
void loadData();
void saveData();
void addBook();
void displayBooks();
void searchByAuthor();
void searchByTitle();
void issueBook();
void returnBook();
void totalCount();
void menu();

// ---------- MAIN ----------
int main() {
    loadData();
    menu();
    saveData();
    return 0;
}

// ---------- MENU ----------
void menu() {
    int choice;
    do {
        cout << "\n=========================================\n";
        cout << "        ADVANCED LIBRARY SYSTEM           \n";
        cout << "=========================================\n";
        cout << "1. Add New Book\n";
        cout << "2. Display All Books\n";
        cout << "3. Search Book by Author\n";
        cout << "4. Search Book by Title\n";
        cout << "5. Issue Book\n";
        cout << "6. Return Book\n";
        cout << "7. Total Number of Books\n";
        cout << "0. Exit\n";
        cout << "-----------------------------------------\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addBook(); break;
            case 2: displayBooks(); break;
            case 3: searchByAuthor(); break;
            case 4: searchByTitle(); break;
            case 5: issueBook(); break;
            case 6: returnBook(); break;
            case 7: totalCount(); break;
            case 0: cout << "\nExiting system...\n"; break;
            default: cout << "\nInvalid choice!\n";
        }
    } while (choice != 0);
}

// ---------- ADD BOOK ----------
void addBook() {
    cout << "\nEnter Book Name: ";
    cin >> books[totalBooks].name;
    cout << "Enter Author Name: ";
    cin >> books[totalBooks].author;
    cout << "Enter Book Title: ";
    cin >> books[totalBooks].title;
    cout << "Enter Book Number: ";
    cin >> books[totalBooks].number;

    books[totalBooks].issued = false;
    totalBooks++;

    cout << "\nBook added successfully!\n";
}

// ---------- DISPLAY BOOKS ----------
void displayBooks() {
    if (totalBooks == 0) {
        cout << "\nNo books available.\n";
        return;
    }

    for (int i = 0; i < totalBooks; i++) {
        cout << "\n-----------------------------\n";
        cout << "Book " << i + 1 << endl;
        cout << "Name   : " << books[i].name << endl;
        cout << "Author : " << books[i].author << endl;
        cout << "Title  : " << books[i].title << endl;
        cout << "Number : " << books[i].number << endl;
        cout << "Status : " 
             << (books[i].issued ? "Issued" : "Available") << endl;
    }
}

// ---------- SEARCH BY AUTHOR ----------
void searchByAuthor() {
    string author;
    bool found = false;

    cout << "\nEnter author name: ";
    cin >> author;

    for (int i = 0; i < totalBooks; i++) {
        if (books[i].author == author) {
            cout << "\nBook Found:\n";
            cout << "Title: " << books[i].title << endl;
            cout << "Status: "
                 << (books[i].issued ? "Issued" : "Available") << endl;
            found = true;
        }
    }

    if (!found)
        cout << "\nNo book found for this author.\n";
}

// ---------- SEARCH BY TITLE ----------
void searchByTitle() {
    string title;
    bool found = false;

    cout << "\nEnter book title: ";
    cin >> title;

    for (int i = 0; i < totalBooks; i++) {
        if (books[i].title == title) {
            cout << "\nBook Found:\n";
            cout << "Author: " << books[i].author << endl;
            cout << "Status: "
                 << (books[i].issued ? "Issued" : "Available") << endl;
            found = true;
        }
    }

    if (!found)
        cout << "\nBook not found.\n";
}

// ---------- ISSUE BOOK ----------
void issueBook() {
    int num;
    cout << "\nEnter book number: ";
    cin >> num;

    for (int i = 0; i < totalBooks; i++) {
        if (books[i].number == num) {
            if (!books[i].issued) {
                books[i].issued = true;
                cout << "\nBook issued successfully!\n";
            } else {
                cout << "\nBook already issued.\n";
            }
            return;
        }
    }
    cout << "\nInvalid book number.\n";
}

// ---------- RETURN BOOK ----------
void returnBook() {
    int num;
    cout << "\nEnter book number: ";
    cin >> num;

    for (int i = 0; i < totalBooks; i++) {
        if (books[i].number == num) {
            if (books[i].issued) {
                books[i].issued = false;
                cout << "\nBook returned successfully!\n";
            } else {
                cout << "\nBook was not issued.\n";
            }
            return;
        }
    }
    cout << "\nInvalid book number.\n";
}

// ---------- TOTAL COUNT ----------
void totalCount() {
    cout << "\nTotal books in library: " << totalBooks << endl;
}

// ---------- FILE HANDLING ----------
void saveData() {
    ofstream file("library.txt");
    file << totalBooks << endl;
    for (int i = 0; i < totalBooks; i++) {
        file << books[i].name << " "
             << books[i].author << " "
             << books[i].title << " "
             << books[i].number << " "
             << books[i].issued << endl;
    }
    file.close();
}

void loadData() {
    ifstream file("library.txt");
    if (!file)
        return;

    file >> totalBooks;
    for (int i = 0; i < totalBooks; i++) {
        file >> books[i].name
             >> books[i].author
             >> books[i].title
             >> books[i].number
             >> books[i].issued;
    }
    file.close();
}
