/* Project On Librabry Management System Build Using C++*/

/* Made By Anubhav Singh Rajput*/

#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
#include <algorithm>
#include <cctype>
#include <limits>

using namespace std;

class Book {
public:
    string title, author, isbn;
    int id;
    bool available = true;

    Book(int i, string t, string a, string is) : id(i), title(t), author(a), isbn(is) {}
};

class Member {
public:
    string name, memberId;
    vector<string> borrowedBooks;  // ISBNs

    Member(string n, string id) : name(n), memberId(id) {}
};

class Library {
private:
    vector<Book> books;
    vector<Member> members;
    int nextBookId = 1;

    void loadBooks() {
        ifstream file("books.txt");
        if (file.is_open()) {
            string line;
            while (getline(file, line)) {
                stringstream ss(line);
                int id; string t, a, is; bool avail;
                ss >> id >> t >> a >> is >> avail;
                books.emplace_back(id, t, a, is);
                books.back().available = avail;
                nextBookId = max(nextBookId, id + 1);
            }
            file.close();
        }
    }

    void saveBooks() {
        ofstream file("books.txt");
        for (const auto& b : books) {
            file << b.id << " " << b.title << " " << b.author << " " 
                 << b.isbn << " " << b.available << endl;
        }
        file.close();
    }

    void loadMembers() {
        ifstream file("members.txt");
        if (file.is_open()) {
            string line;
            while (getline(file, line)) {
                stringstream ss(line);
                string n, id; int count;
                ss >> n >> id >> count;
                members.emplace_back(n, id);
                for (int i = 0; i < count; ++i) {
                    string isbn;
                    ss >> isbn;
                    members.back().borrowedBooks.push_back(isbn);
                }
            }
            file.close();
        }
    }

    void saveMembers() {
        ofstream file("members.txt");
        for (const auto& m : members) {
            file << m.name << " " << m.memberId << " " << m.borrowedBooks.size();
            for (const string& isbn : m.borrowedBooks) {
                file << " " << isbn;
            }
            file << endl;
        }
        file.close();
    }

public:
    Library() {
        loadBooks();
        loadMembers();
    }

    ~Library() {
        saveBooks();
        saveMembers();
    }

    void addBook() {
        string title, author, isbn;
        cout << "Enter title: ";
        cin.ignore();
        getline(cin, title);
        cout << "Enter author: ";
        getline(cin, author);
        cout << "Enter ISBN: ";
        getline(cin, isbn);
        books.emplace_back(nextBookId++, title, author, isbn);
        cout << "Book added with ID: " << nextBookId - 1 << endl;
    }

    void displayBooks() {
        if (books.empty()) {
            cout << "No books available.\n";
            return;
        }
        cout << left << setw(5) << "ID" << setw(20) << "Title" << setw(15) << "Author" 
             << setw(12) << "ISBN" << "Available" << endl;
        cout << string(65, '-') << endl;
        for (const auto& b : books) {
            cout << left << setw(5) << b.id << setw(20) << b.title << setw(15) << b.author 
                 << setw(12) << b.isbn << (b.available ? "Yes" : "No") << endl;
        }
    }

    void searchBook() {
        string keyword;
        cout << "Enter title/author/ISBN to search: ";
        cin.ignore();
        getline(cin, keyword);
        bool found = false;
        for (const auto& b : books) {
            if (b.title.find(keyword) != string::npos || 
                b.author.find(keyword) != string::npos || 
                b.isbn.find(keyword) != string::npos) {
                cout << "ID: " << b.id << ", " << b.title << " by " << b.author 
                     << " (ISBN: " << b.isbn << ") - " << (b.available ? "Available" : "Issued") << endl;
                found = true;
            }
        }
        if (!found) cout << "No books found.\n";
    }

    void removeBook() {
        int id;
        cout << "Enter book ID to remove: ";
        cin >> id;
        auto it = find_if(books.begin(), books.end(), [id](const Book& b){ return b.id == id; });
        if (it != books.end()) {
            books.erase(it);
            cout << "Book removed.\n";
        } else {
            cout << "Book not found.\n";
        }
    }

    void addMember() {
        string name, id;
        cout << "Enter member name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Enter member ID: ";
        getline(cin, id);
        members.emplace_back(name, id);
        cout << "Member added.\n";
    }

    void issueBook() {
        string memberId, isbn;
        cout << "Enter member ID: ";
        cin.ignore();
        getline(cin, memberId);
        cout << "Enter book ISBN: ";
        getline(cin, isbn);

        auto memIt = find_if(members.begin(), members.end(), 
                             [&memberId](const Member& m){ return m.memberId == memberId; });
        if (memIt == members.end()) {
            cout << "Member not found.\n";
            return;
        }

        auto bookIt = find_if(books.begin(), books.end(), 
                              [&isbn](const Book& b){ return b.isbn == isbn && b.available; });
        if (bookIt != books.end()) {
            memIt->borrowedBooks.push_back(isbn);
            bookIt->available = false;
            cout << "Book issued successfully.\n";
        } else {
            cout << "Book not available or not found.\n";
        }
    }

    void returnBook() {
        string memberId, isbn;
        cout << "Enter member ID: ";
        cin.ignore();
        getline(cin, memberId);
        cout << "Enter book ISBN: ";
        getline(cin, isbn);

        auto memIt = find_if(members.begin(), members.end(), 
                             [&memberId](const Member& m){ return m.memberId == memberId; });
        if (memIt == members.end()) {
            cout << "Member not found.\n";
            return;
        }

        auto bookIt = find_if(books.begin(), books.end(), 
                              [&isbn](const Book& b){ return b.isbn == isbn; });
        if (bookIt != books.end()) {
            auto isbnIt = find(memIt->borrowedBooks.begin(), memIt->borrowedBooks.end(), isbn);
            if (isbnIt != memIt->borrowedBooks.end()) {
                memIt->borrowedBooks.erase(isbnIt);
                bookIt->available = true;
                cout << "Book returned successfully.\n";
            } else {
                cout << "Member doesn't have this book.\n";
            }
        } else {
            cout << "Book not found.\n";
        }
    }

    void displayMembers() {
        if (members.empty()) {
            cout << "No members.\n";
            return;
        }
        cout << left << setw(20) << "Name" << setw(12) << "ID" << "Borrowed Books" << endl;
        cout << string(50, '-') << endl;
        for (const auto& m : members) {
            cout << left << setw(20) << m.name << setw(12) << m.memberId 
                 << m.borrowedBooks.size() << endl;
        }
    }
};

int main() {
    Library lib;
    int choice;

    cout << "=== Library Management System ===\n";

    while (true) {
        cout << "\n1. Add Book\n2. View Books\n3. Search Book\n4. Remove Book\n";
        cout << "5. Add Member\n6. View Members\n7. Issue Book\n8. Return Book\n9. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: lib.addBook(); break;
            case 2: lib.displayBooks(); break;
            case 3: lib.searchBook(); break;
            case 4: lib.removeBook(); break;
            case 5: lib.addMember(); break;
            case 6: lib.displayMembers(); break;
            case 7: lib.issueBook(); break;
            case 8: lib.returnBook(); break;
            case 9: cout << "Goodbye!\n"; return 0;
            default: cout << "Invalid choice!\n";
        }
    }
    return 0;
}
