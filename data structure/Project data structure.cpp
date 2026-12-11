#include <iostream>
#include <string>

using namespace std;
// ==========================================
// 1. Queue Implementation (For Waiting List)
// ==========================================
struct StudentNode {
    string studentName;
    int studentID;
    StudentNode* next;

    StudentNode(string name, int id) {
        studentName = name;
        studentID = id;
        next = nullptr;
    }
};

class WaitingQueue {
private:
    StudentNode* front;
    StudentNode* rear;

public:
    WaitingQueue() {
        front = rear = nullptr;
    }

    bool isEmpty() {
        return front == nullptr;
    }

    // Add student to waiting list (Enqueue)
    void enqueue(string name, int id) {
        StudentNode* newNode = new StudentNode(name, id);
        if (rear == nullptr) {
            front = rear = newNode;
            return;
        }
        rear->next = newNode;
        rear = newNode;
    }

    // Remove and return first student in queue (Dequeue)
    StudentNode* dequeue() {
        if (isEmpty()) return nullptr;
        StudentNode* temp = front;
        front = front->next;
        if (front == nullptr) rear = nullptr;
        return temp;
    }

    // Display all students waiting for this book
    void displayQueue() {
        if (isEmpty()) {
            cout << "   -> Waiting List: Empty.\n";
            return;
        }
        cout << "   -> Waiting List (FIFO): ";
        StudentNode* current = front;
        while (current != nullptr) {
            cout << "[" << current->studentName << " (ID: " << current->studentID << ")]";
            if (current->next != nullptr) cout << " -> ";
            current = current->next;
        }
        cout << "\n";
    }

    ~WaitingQueue() {
        while (!isEmpty()) {
            StudentNode* temp = dequeue();
            delete temp;
        }
    }
};

// ==========================================
// 2. Linked List Implementation (For Books)
// ==========================================
struct Book {
    int bookID;
    string title;
    string author;
    bool isAvailable;
    string borrowedBy;
    WaitingQueue waitingList; // Each book has its own FIFO waiting queue
    Book* next;

    Book(int id, string t, string a) {
        bookID = id;
        title = t;
        author = a;
        isAvailable = true;
        borrowedBy = "None";
        next = nullptr;
    }
};

class Library {
private:
    Book* head;

public:
    Library() {
        head = nullptr;
    }

    // Helper: Search book by ID
    Book* findBook(int id) {
        Book* current = head;
        while (current != nullptr) {
            if (current->bookID == id) return current;
            current = current->next;
        }
        return nullptr;
    }

    // 1. Add a new book
    void addBook(int id, string title, string author) {
        if (findBook(id) != nullptr) {
            cout << "[Error] Book with ID " << id << " already exists!\n";
            return;
        }
        Book* newBook = new Book(id, title, author);
        if (head == nullptr) {
            head = newBook;
        }
        else {
            Book* current = head;
            while (current->next != nullptr) {
                current = current->next;
            }
            current->next = newBook;
        }
        cout << "[Success] Book '" << title << "' added successfully.\n";
    }

    // 2. Search and display a specific book
    void searchBook(int id) {
        Book* book = findBook(id);
        if (book == nullptr) {
            cout << "[Not Found] No book found with ID " << id << ".\n";
            return;
        }
        cout << "\n--- Book Details ---\n";
        cout << "ID: " << book->bookID << "\n";
        cout << "Title: " << book->title << "\n";
        cout << "Author: " << book->author << "\n";
        cout << "Status: " << (book->isAvailable ? "Available" : "Borrowed by " + book->borrowedBy) << "\n";
        book->waitingList.displayQueue();
        cout << "--------------------\n";
    }

    // 3. Update book information
    void updateBook(int id) {
        Book* book = findBook(id);
        if (book == nullptr) {
            cout << "[Not Found] No book found with ID " << id << ".\n";
            return;
        }
        cin.ignore();
        cout << "Enter new title (current: " << book->title << "): ";
        getline(cin, book->title);
        cout << "Enter new author (current: " << book->author << "): ";
        getline(cin, book->author);
        cout << "[Success] Book updated successfully.\n";
    }

    // 4. Delete a book
    void deleteBook(int id) {
        if (head == nullptr) {
            cout << "[Error] Library is empty.\n";
            return;
        }
        if (head->bookID == id) {
            Book* temp = head;
            head = head->next;
            delete temp;
            cout << "[Success] Book deleted successfully.\n";
            return;
        }
        Book* current = head;
        while (current->next != nullptr && current->next->bookID != id) {
            current = current->next;
        }
        if (current->next == nullptr) {
            cout << "[Not Found] No book found with ID " << id << ".\n";
        }
        else {
            Book* temp = current->next;
            current->next = current->next->next;
            delete temp;
            cout << "[Success] Book deleted successfully.\n";
        }
    }

    // 5. Borrow a book (or join Queue if unavailable)
    void borrowBook(int id, string studentName, int studentID) {
        Book* book = findBook(id);
        if (book == nullptr) {
            cout << "[Not Found] No book found with ID " << id << ".\n";
            return;
        }
        if (book->isAvailable) {
            book->isAvailable = false;
            book->borrowedBy = studentName + " (ID: " + to_string(studentID) + ")";
            cout << "[Success] '" << book->title << "' borrowed by " << studentName << ".\n";
        }
        else {
            cout << "[Notice] Book is currently borrowed. Adding " << studentName << " to the Waiting Queue...\n";
            book->waitingList.enqueue(studentName, studentID);
            cout << "[Success] Added to waiting list!\n";
        }
    }

    // 6. Return a book (Automatically assigns to next student in Queue)
    void returnBook(int id) {
        Book* book = findBook(id);
        if (book == nullptr) {
            cout << "[Not Found] No book found with ID " << id << ".\n";
            return;
        }
        if (book->isAvailable) {
            cout << "[Notice] This book is already in the library.\n";
            return;
        }

        cout << "[Success] Book '" << book->title << "' returned.\n";
        if (!book->waitingList.isEmpty()) {
            StudentNode* nextStudent = book->waitingList.dequeue();
            book->borrowedBy = nextStudent->studentName + " (ID: " + to_string(nextStudent->studentID) + ")";
            cout << "[Auto-Assign] Book automatically assigned to next student in queue: "
                << nextStudent->studentName << " (ID: " << nextStudent->studentID << ").\n";
            delete nextStudent;
        }
        else {
            book->isAvailable = true;
            book->borrowedBy = "None";
        }
    }

    // 7. Display all books
    void displayAllBooks() {
        if (head == nullptr) {
            cout << "\n[Library is currently empty]\n";
            return;
        }
        cout << "\n================ Library Catalog ================\n";
        Book* current = head;
        while (current != nullptr) {
            cout << "ID: " << current->bookID << " | Title: " << current->title
                << " | Author: " << current->author
                << " | Status: " << (current->isAvailable ? "Available" : "Borrowed by " + current->borrowedBy) << "\n";
            current->waitingList.displayQueue();
            cout << "-------------------------------------------------\n";
            current = current->next;
        }
    }

    // Destructor to free dynamic memory
    ~Library() {
        while (head != nullptr) {
            Book* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

// ==========================================
// 3. Main Menu (Console Interface)
// ==========================================
int main() {
    Library lib;
    int choice, id, studentID;
    string title, author, studentName;

    // Sample initial data for quick testing
    lib.addBook(101, "Data Structures and Algorithms", "Mark Allen Weiss");
    lib.addBook(102, "Clean Code", "Robert C. Martin");

    do {
        cout << "\n===== Library Management System =====\n";
        cout << "1. Add New Book\n";
        cout << "2. Search Book by ID\n";
        cout << "3. Update Book Details\n";
        cout << "4. Delete Book\n";
        cout << "5. Borrow Book\n";
        cout << "6. Return Book\n";
        cout << "7. Display All Books\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter Book ID: ";
            cin >> id;
            cin.ignore();
            cout << "Enter Book Title: ";
            getline(cin, title);
            cout << "Enter Author Name: ";
            getline(cin, author);
            lib.addBook(id, title, author);
            break;

        case 2:
            cout << "Enter Book ID to search: ";
            cin >> id;
            lib.searchBook(id);
            break;

        case 3:
            cout << "Enter Book ID to update: ";
            cin >> id;
            lib.updateBook(id);
            break;

        case 4:
            cout << "Enter Book ID to delete: ";
            cin >> id;
            lib.deleteBook(id);
            break;

        case 5:
            cout << "Enter Book ID to borrow: ";
            cin >> id;
            cin.ignore();
            cout << "Enter Student Name: ";
            getline(cin, studentName);
            cout << "Enter Student ID: ";
            cin >> studentID;
            lib.borrowBook(id, studentName, studentID);
            break;

        case 6:
            cout << "Enter Book ID to return: ";
            cin >> id;
            lib.returnBook(id);
            break;

        case 7:
            lib.displayAllBooks();
            break;

        case 0:
            cout << "Exiting program. Goodbye!\n";
            break;

        default:
            cout << "[Invalid Choice] Please try again.\n";
        }
    } while (choice != 0);

    return 0;
}