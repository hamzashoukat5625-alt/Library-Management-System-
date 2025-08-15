#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
using namespace std;

struct Book {
    int id;
    string title;
    string author;
    float price;
};

void addBook() {
    ofstream file("library.txt", ios::app);
    Book b;
    cout << "\nEnter Book ID: ";
    cin >> b.id;
    cin.ignore();
    cout << "Enter Title: ";
    getline(cin, b.title);
    cout << "Enter Author: ";
    getline(cin, b.author);
    cout << "Enter Price: ";
    cin >> b.price;

    file << b.id << "|" << b.title << "|" << b.author << "|" << b.price << "\n";
    file.close();
    cout << "Book added successfully!\n";
}

void viewBooks() {
    ifstream file("library.txt");
    Book b;
    string line;
    cout << "\n--- Library Books ---\n";
    cout << left << setw(10) << "ID" << setw(30) << "Title" << setw(20) << "Author" << setw(10) << "Price\n";
    cout << "-----------------------------------------------------------------------\n";
    while (getline(file, line)) {
        size_t pos1 = line.find('|');
        size_t pos2 = line.find('|', pos1 + 1);
        size_t pos3 = line.find('|', pos2 + 1);
        b.id = stoi(line.substr(0, pos1));
        b.title = line.substr(pos1 + 1, pos2 - pos1 - 1);
        b.author = line.substr(pos2 + 1, pos3 - pos2 - 1);
        b.price = stof(line.substr(pos3 + 1));
        cout << left << setw(10) << b.id << setw(30) << b.title << setw(20) << b.author << setw(10) << b.price << "\n";
    }
    file.close();
}

void searchBook() {
    ifstream file("library.txt");
    Book b;
    string line;
    int searchId;
    bool found = false;

    cout << "\nEnter Book ID to search: ";
    cin >> searchId;

    while (getline(file, line)) {
        size_t pos1 = line.find('|');
        size_t pos2 = line.find('|', pos1 + 1);
        size_t pos3 = line.find('|', pos2 + 1);
        b.id = stoi(line.substr(0, pos1));
        b.title = line.substr(pos1 + 1, pos2 - pos1 - 1);
        b.author = line.substr(pos2 + 1, pos3 - pos2 - 1);
        b.price = stof(line.substr(pos3 + 1));

        if (b.id == searchId) {
            cout << "\nBook Found:\n";
            cout << "ID: " << b.id << "\nTitle: " << b.title << "\nAuthor: " << b.author << "\nPrice: " << b.price << "\n";
            found = true;
            break;
        }
    }
    if (!found) {
        cout << "Book not found!\n";
    }
    file.close();
}

void deleteBook() {
    ifstream file("library.txt");
    ofstream temp("temp.txt");
    Book b;
    string line;
    int deleteId;
    bool deleted = false;

    cout << "\nEnter Book ID to delete: ";
    cin >> deleteId;

    while (getline(file, line)) {
        size_t pos1 = line.find('|');
        size_t pos2 = line.find('|', pos1 + 1);
        size_t pos3 = line.find('|', pos2 + 1);
        b.id = stoi(line.substr(0, pos1));

        if (b.id != deleteId) {
            temp << line << "\n";
        } else {
            deleted = true;
        }
    }
    file.close();
    temp.close();
    remove("library.txt");
    rename("temp.txt", "library.txt");

    if (deleted)
        cout << "Book deleted successfully!\n";
    else
        cout << "Book not found!\n";
}

int main() {
    int choice;
    do {
        cout << "\n===== Library Management System =====\n";
        cout << "1. Add Book\n";
        cout << "2. View All Books\n";
        cout << "3. Search Book\n";
        cout << "4. Delete Book\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addBook(); break;
            case 2: viewBooks(); break;
            case 3: searchBook(); break;
            case 4: deleteBook(); break;
            case 5: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice! Try again.\n";
        }
    } while (choice != 5);

    return 0;
}
