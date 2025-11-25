#include <iostream>
#include <string>
#include <algorithm>
#include <ctime>
using namespace std;

struct Book {
    string title, author, isbn;
    bool available;
    Book* next;
};

struct User {
    string id, name, contact;
    User* next;
};

struct Transaction {
    string userId, userName;
    string bookTitle, bookISBN;
    string type;
    string timestamp;
    Transaction* next;
};

Book* bookHead = NULL;
User* userHead = NULL;
Transaction* transHead = NULL;

string getTimestamp() {
    time_t now = time(0);
    char* dt = ctime(&now);
    return string(dt);
}

void addBook() {
    Book* newBook = new Book;
    cout << "Enter Book Title: ";
    cin.ignore();
    getline(cin, newBook->title);
    cout << "Enter Author: ";
    getline(cin, newBook->author);
    cout << "Enter ISBN: ";
    getline(cin, newBook->isbn);

    newBook->available = true;
    newBook->next = bookHead;
    bookHead = newBook;

    cout << "Book added successfully!\n";
}

void addUser() {
    User* newUser = new User;
    cout << "Enter User ID: ";
    cin >> newUser->id;
    cout << "Enter User Name: ";
    cin.ignore();
    getline(cin, newUser->name);
    cout << "Enter Contact: ";
    getline(cin, newUser->contact);

    newUser->next = userHead;
    userHead = newUser;

    cout << "User added successfully!\n";
}

Book* searchBook(string key) {
    Book* temp = bookHead;
    while (temp != NULL) {
        if (temp->title == key || temp->author == key || temp->isbn == key)
            return temp;
        temp = temp->next;
    }
    return NULL;
}

User* searchUser(string key) {
    User* temp = userHead;
    while (temp != NULL) {
        if (temp->id == key || temp->name == key)
            return temp;
        temp = temp->next;
    }
    return NULL;
}

void logTransaction(string uid, string uname, string title, string isbn, string type) {
    Transaction* newT = new Transaction;
    newT->userId = uid;
    newT->userName = uname;
    newT->bookTitle = title;
    newT->bookISBN = isbn;
    newT->type = type;
    newT->timestamp = getTimestamp();
    newT->next = transHead;
    transHead = newT;
}

void borrowBook() {
    string uid, key;
    cout << "Enter User ID or Name: ";
    cin.ignore();
    getline(cin, uid);

    User* user = searchUser(uid);
    if (!user) { cout << "User not found!\n"; return; }

    cout << "Enter Book Title/Author/ISBN: ";
    getline(cin, key);

    Book* book = searchBook(key);
    if (!book) { cout << "Book not found!\n"; return; }

    if (!book->available) {
        cout << "Book is already borrowed!\n";
        return;
    }

    book->available = false;
    logTransaction(user->id, user->name, book->title, book->isbn, "BORROW");
    cout << "Book borrowed successfully!\n";
}

void returnBook() {
    string key;
    cout << "Enter Book Title/Author/ISBN: ";
    cin.ignore();
    getline(cin, key);

    Book* book = searchBook(key);
    if (!book) { cout << "Book not found!\n"; return; }

    if (book->available) {
        cout << "Book is not borrowed!\n";
        return;
    }

    book->available = true;
    logTransaction("LIBRARY", "SYSTEM", book->title, book->isbn, "RETURN");
    cout << "Book returned successfully!\n";
}

void displayBooks() {
    Book* temp = bookHead;
    cout << "\n--- BOOK LIST ---\n";
    while (temp != NULL) {
        cout << "Title: " << temp->title << ", Author: " << temp->author
            << ", ISBN: " << temp->isbn
            << ", Availability: " << (temp->available ? "Available" : "Borrowed") << endl;
        temp = temp->next;
    }
}

void displayTransactions() {
    Transaction* temp = transHead;
    cout << "\n--- TRANSACTION HISTORY ---\n";
    while (temp != NULL) {
        cout << temp->timestamp << " | "
             << temp->type << " | "
             << temp->userName << " | "
             << temp->bookTitle << endl;
        temp = temp->next;
    }
}

void sortBooksByTitle() {
    if (!bookHead) return;

    bool swapped;
    Book* ptr;
    do {
        swapped = false;
        ptr = bookHead;
        while (ptr->next != NULL) {
            if (ptr->title > ptr->next->title) {
                swap(ptr->title, ptr->next->title);
                swap(ptr->author, ptr->next->author);
                swap(ptr->isbn, ptr->next->isbn);
                swap(ptr->available, ptr->next->available);
                swapped = true;
            }
            ptr = ptr->next;
        }
    } while (swapped);

    cout << "Books sorted by Title.\n";
}

void displayUsers() {
    User* temp = userHead;
    cout << "\n--- USER LIST ---\n";
    while (temp != NULL) {
        cout << "ID: " << temp->id 
             << ", Name: " << temp->name
             << ", Contact: " << temp->contact 
             << endl;
        temp = temp->next;
    }
}

void searchBooksByKey() {
    string key;
    cin.ignore();
    cout << "Enter keyword to search (Title/Author/ISBN): ";
    getline(cin, key);

    Book* temp = bookHead;
    bool found = false;

    cout << "\n--- SEARCH RESULTS FOR \"" << key << "\" ---\n";

    while (temp != NULL) {
        string t = temp->title;
        string a = temp->author;
        string i = temp->isbn;
        string k = key;

        transform(t.begin(), t.end(), t.begin(), ::tolower);
        transform(a.begin(), a.end(), a.begin(), ::tolower);
        transform(i.begin(), i.end(), i.begin(), ::tolower);
        transform(k.begin(), k.end(), k.begin(), ::tolower);

        if (t.find(k) != string::npos ||
            a.find(k) != string::npos ||
            i.find(k) != string::npos)
        {
            cout << "Title: " << temp->title
                 << ", Author: " << temp->author
                 << ", ISBN: " << temp->isbn
                 << ", Availability: " 
                 << (temp->available ? "Available" : "Borrowed")
                 << endl;

            found = true;
        }

        temp = temp->next;
    }

    if (!found)
        cout << "No matching books found.\n";
}

int main() {
    int choice;

    while (true) {
        cout << "\n===== LIBRARY MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Book\n";
        cout << "2. Add User\n";
        cout << "3. Borrow Book\n";
        cout << "4. Return Book\n";
        cout << "5. Display Books\n";
        cout << "6. Display Transactions\n";
        cout << "7. Sort Books by Title\n";
        cout << "8. Display Users\n";
        cout << "9. Search Books\n";
        cout << "10. Exit\n";
        cout << "Choose an option: ";
        cin >> choice;

        switch (choice) {
            case 1: addBook(); break;
            case 2: addUser(); break;
            case 3: borrowBook(); break;
            case 4: returnBook(); break;
            case 5: displayBooks(); break;
            case 6: displayTransactions(); break;
            case 7: sortBooksByTitle(); break;
            case 8: displayUsers(); break;
            case 9: searchBooksByKey(); break;
            case 10: return 0;
            default: cout << "Invalid choice!\n";
        }
    }
}


