#include <iostream>
#include <fstream>
using namespace std;

class Book {
    int bookID;
    string title;
    string author;
    int copies;

public:
    void addBook();
    void displayBook();
    void issueBook();
    void returnBook();
};

void Book::addBook() {
    ofstream file("library.txt", ios::app);

    cout << "Enter Book ID: ";
    cin >> bookID;

    cout << "Enter Book Title (use _ instead of space): ";
    cin >> title;

    cout << "Enter Author Name (use _ instead of space): ";
    cin >> author;

    cout << "Enter Number of Copies: ";
    cin >> copies;

    file << bookID << "|" << title << "|" << author << "|" << copies << endl;
    file.close();

    cout << "Book Added Successfully!\n";
}

void Book::displayBook() {
    ifstream file("library.txt");

    int id, copies;
    string title, author;
    char ch;

    cout << "\n--- Book Records ---\n";

    while (file >> id >> ch) {
        getline(file, title, '|');
        getline(file, author, '|');
        file >> copies;

        cout << "ID: " << id << endl;
        cout << "Title: " << title << endl;
        cout << "Author: " << author << endl;
        cout << "Copies: " << copies << endl;
        cout << "----------------------\n";
    }

    file.close();
}

void Book::issueBook() {
    int id, found = 0;
    cout << "Enter Book ID to issue: ";
    cin >> id;

    ifstream file("library.txt");
    ofstream temp("temp.txt");

    int bID, copies;
    string title, author;
    char ch;

    while (file >> bID >> ch) {
        getline(file, title, '|');
        getline(file, author, '|');
        file >> copies;

        if (bID == id) {
            found = 1;
            if (copies > 0) {
                copies--;
                cout << "Book Issued Successfully!\n";
            } else {
                cout << "No copies available!\n";
            }
        }

        temp << bID << "|" << title << "|" << author << "|" << copies << endl;
    }

    file.close();
    temp.close();

    remove("library.txt");
    rename("temp.txt", "library.txt");

    if (!found)
        cout << "Book not found!\n";
}

void Book::returnBook() {
    int id, found = 0;
    cout << "Enter Book ID to return: ";
    cin >> id;

    ifstream file("library.txt");
    ofstream temp("temp.txt");

    int bID, copies;
    string title, author;
    char ch;

    while (file >> bID >> ch) {
        getline(file, title, '|');
        getline(file, author, '|');
        file >> copies;

        if (bID == id) {
            found = 1;
            copies++;
            cout << "Book Returned Successfully!\n";
        }

        temp << bID << "|" << title << "|" << author << "|" << copies << endl;
    }

    file.close();
    temp.close();

    remove("library.txt");
    rename("temp.txt", "library.txt");

    if (!found)
        cout << "Book not found!\n";
}

int main() {
    Book b;
    int choice;

    do {
        cout << "\n===== Library Management System =====\n";
        cout << "1. Add Book\n";
        cout << "2. Display Books\n";
        cout << "3. Issue Book\n";
        cout << "4. Return Book\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                b.addBook();
                break;
            case 2:
                b.displayBook();
                break;
            case 3:
                b.issueBook();
                break;
            case 4:
                b.returnBook();
                break;
            case 5:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 5);

    return 0;
}