/*
 * Library Management System
 * ---------------------------
 * A console-based C++ application that manages books, members, and
 * borrowing records using Object-Oriented Programming and file handling.
 *
 * Features:
 *   1. Add new book
 *   2. Register new member
 *   3. Issue book to member
 *   4. Return book
 *   5. Search book by title
 *   6. Search book by author
 *   7. Display all books
 *   8. Display all members
 *   0. Exit
 *
 * Data is stored persistently in "books.txt" and "members.txt" using file I/O.
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <iomanip>
#include <limits>

using namespace std;

const string BOOKS_FILE = "books.txt";
const string MEMBERS_FILE = "members.txt";

// ---------- Book class (OOP) ----------
class Book {
private:
    int bookId;
    string title;
    string author;
    bool isIssued;
    int issuedToMemberId; // -1 if not issued

public:
    Book() : bookId(0), title(""), author(""), isIssued(false), issuedToMemberId(-1) {}

    Book(int bookId, string title, string author, bool isIssued, int issuedToMemberId) {
        this->bookId = bookId;
        this->title = title;
        this->author = author;
        this->isIssued = isIssued;
        this->issuedToMemberId = issuedToMemberId;
    }

    // Getters
    int getBookId() const { return bookId; }
    string getTitle() const { return title; }
    string getAuthor() const { return author; }
    bool getIsIssued() const { return isIssued; }
    int getIssuedToMemberId() const { return issuedToMemberId; }

    // Issue / Return operations
    void issueTo(int memberId) {
        isIssued = true;
        issuedToMemberId = memberId;
    }

    void returnBook() {
        isIssued = false;
        issuedToMemberId = -1;
    }

    void display() const {
        cout << left << setw(8) << bookId << setw(25) << title
             << setw(20) << author << setw(12) << (isIssued ? "Issued" : "Available");
        if (isIssued) cout << "(Member ID: " << issuedToMemberId << ")";
        cout << "\n";
    }

    string toFileString() const {
        ostringstream oss;
        oss << bookId << "|" << title << "|" << author << "|"
            << isIssued << "|" << issuedToMemberId;
        return oss.str();
    }

    static Book fromFileString(const string& line) {
        stringstream ss(line);
        string idStr, title, author, issuedStr, memberIdStr;

        getline(ss, idStr, '|');
        getline(ss, title, '|');
        getline(ss, author, '|');
        getline(ss, issuedStr, '|');
        getline(ss, memberIdStr, '|');

        return Book(stoi(idStr), title, author, stoi(issuedStr) != 0, stoi(memberIdStr));
    }
};

// ---------- Member class (OOP) ----------
class Member {
private:
    int memberId;
    string name;

public:
    Member() : memberId(0), name("") {}
    Member(int memberId, string name) {
        this->memberId = memberId;
        this->name = name;
    }

    int getMemberId() const { return memberId; }
    string getName() const { return name; }

    void display() const {
        cout << left << setw(12) << memberId << setw(25) << name << "\n";
    }

    string toFileString() const {
        ostringstream oss;
        oss << memberId << "|" << name;
        return oss.str();
    }

    static Member fromFileString(const string& line) {
        stringstream ss(line);
        string idStr, name;

        getline(ss, idStr, '|');
        getline(ss, name, '|');

        return Member(stoi(idStr), name);
    }
};

// ---------- Library class: manages books, members, and file I/O ----------
class Library {
private:
    vector<Book> books;
    vector<Member> members;

    void loadBooks() {
        books.clear();
        ifstream file(BOOKS_FILE);
        string line;
        if (!file) return;
        while (getline(file, line)) {
            if (line.empty()) continue;
            books.push_back(Book::fromFileString(line));
        }
        file.close();
    }

    void saveBooks() const {
        ofstream file(BOOKS_FILE, ios::trunc);
        for (const auto& b : books) file << b.toFileString() << "\n";
        file.close();
    }

    void loadMembers() {
        members.clear();
        ifstream file(MEMBERS_FILE);
        string line;
        if (!file) return;
        while (getline(file, line)) {
            if (line.empty()) continue;
            members.push_back(Member::fromFileString(line));
        }
        file.close();
    }

    void saveMembers() const {
        ofstream file(MEMBERS_FILE, ios::trunc);
        for (const auto& m : members) file << m.toFileString() << "\n";
        file.close();
    }

    bool memberExists(int memberId) const {
        for (const auto& m : members) {
            if (m.getMemberId() == memberId) return true;
        }
        return false;
    }

public:
    Library() {
        loadBooks();
        loadMembers();
    }

    // ---------- Add Book ----------
    void addBook() {
        int id;
        string title, author;

        cout << "\n--- Add New Book ---\n";
        cout << "Enter Book ID: ";
        cin >> id;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        for (const auto& b : books) {
            if (b.getBookId() == id) {
                cout << "A book with this ID already exists!\n";
                return;
            }
        }

        cout << "Enter Title: ";
        getline(cin, title);
        cout << "Enter Author: ";
        getline(cin, author);

        books.push_back(Book(id, title, author, false, -1));
        saveBooks();
        cout << "\nBook added successfully!\n";
    }

    // ---------- Register Member ----------
    void registerMember() {
        int id;
        string name;

        cout << "\n--- Register New Member ---\n";
        cout << "Enter Member ID: ";
        cin >> id;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (memberExists(id)) {
            cout << "A member with this ID already exists!\n";
            return;
        }

        cout << "Enter Member Name: ";
        getline(cin, name);

        members.push_back(Member(id, name));
        saveMembers();
        cout << "\nMember registered successfully!\n";
    }

    // ---------- Issue Book ----------
    void issueBook() {
        int bookId, memberId;
        cout << "\n--- Issue Book ---\n";
        cout << "Enter Book ID: ";
        cin >> bookId;
        cout << "Enter Member ID: ";
        cin >> memberId;

        if (!memberExists(memberId)) {
            cout << "\nMember not found. Please register the member first.\n";
            return;
        }

        for (auto& b : books) {
            if (b.getBookId() == bookId) {
                if (b.getIsIssued()) {
                    cout << "\nThis book is already issued to Member ID: "
                         << b.getIssuedToMemberId() << "\n";
                    return;
                }
                b.issueTo(memberId);
                saveBooks();
                cout << "\nBook issued successfully!\n";
                return;
            }
        }
        cout << "\nBook not found.\n";
    }

    // ---------- Return Book ----------
    void returnBook() {
        int bookId;
        cout << "\n--- Return Book ---\n";
        cout << "Enter Book ID: ";
        cin >> bookId;

        for (auto& b : books) {
            if (b.getBookId() == bookId) {
                if (!b.getIsIssued()) {
                    cout << "\nThis book was not issued.\n";
                    return;
                }
                b.returnBook();
                saveBooks();
                cout << "\nBook returned successfully!\n";
                return;
            }
        }
        cout << "\nBook not found.\n";
    }

    // ---------- Search by Title ----------
    void searchByTitle() const {
        string title;
        cout << "\nEnter Title to search: ";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(cin, title);

        bool found = false;
        for (const auto& b : books) {
            if (b.getTitle() == title) {
                b.display();
                found = true;
            }
        }
        if (!found) cout << "\nNo book found with that title.\n";
    }

    // ---------- Search by Author ----------
    void searchByAuthor() const {
        string author;
        cout << "\nEnter Author to search: ";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(cin, author);

        bool found = false;
        for (const auto& b : books) {
            if (b.getAuthor() == author) {
                b.display();
                found = true;
            }
        }
        if (!found) cout << "\nNo book found by that author.\n";
    }

    // ---------- Display All Books ----------
    void displayBooks() const {
        if (books.empty()) {
            cout << "\nNo books found.\n";
            return;
        }
        cout << "\n-------------------------------------------------------------------\n";
        cout << left << setw(8) << "ID" << setw(25) << "Title"
             << setw(20) << "Author" << setw(12) << "Status" << "\n";
        cout << "-------------------------------------------------------------------\n";
        for (const auto& b : books) b.display();
        cout << "-------------------------------------------------------------------\n";
        cout << "Total Books: " << books.size() << "\n";
    }

    // ---------- Display All Members ----------
    void displayMembers() const {
        if (members.empty()) {
            cout << "\nNo members found.\n";
            return;
        }
        cout << "\n---------------------------------------\n";
        cout << left << setw(12) << "Member ID" << setw(25) << "Name" << "\n";
        cout << "---------------------------------------\n";
        for (const auto& m : members) m.display();
        cout << "---------------------------------------\n";
        cout << "Total Members: " << members.size() << "\n";
    }
};

// ---------- Menu ----------
void showMenu() {
    cout << "\n=========================================================\n";
    cout << "              LIBRARY MANAGEMENT SYSTEM (C++)            \n";
    cout << "=========================================================\n";
    cout << "1. Add New Book\n";
    cout << "2. Register New Member\n";
    cout << "3. Issue Book\n";
    cout << "4. Return Book\n";
    cout << "5. Search Book by Title\n";
    cout << "6. Search Book by Author\n";
    cout << "7. Display All Books\n";
    cout << "8. Display All Members\n";
    cout << "0. Exit\n";
    cout << "=========================================================\n";
}

// ---------- Main ----------
int main() {
    Library library;
    int choice;

    do {
        showMenu();
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: library.addBook(); break;
            case 2: library.registerMember(); break;
            case 3: library.issueBook(); break;
            case 4: library.returnBook(); break;
            case 5: library.searchByTitle(); break;
            case 6: library.searchByAuthor(); break;
            case 7: library.displayBooks(); break;
            case 8: library.displayMembers(); break;
            case 0: cout << "\nExiting... Thank you for using the Library System!\n"; break;
            default: cout << "\nInvalid choice. Please try again.\n";
        }

    } while (choice != 0);

    return 0;
}
