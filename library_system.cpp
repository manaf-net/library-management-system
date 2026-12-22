#include <iostream>
#include <string>
using namespace std;

const int TABLE_SIZE = 11;
const int QUEUE_SIZE = 6;

class Book {
public:
    int bookID;
    string title;
    string author;
    int year;
    bool isAvailable;
    int borrowedBy;

    Book() {
        bookID = 0;
        year = 0;
        isAvailable = true;
        borrowedBy = 0;
    }
};

class Member {
public:
    int memberID;
    string name;
    int borrowedCount;

    Member() {
        memberID = 0;
        borrowedCount = 0;
    }
};

struct BorrowRequest {
    int memberID;
    int bookID;
};

enum SlotState { EMPTY, OCCUPIED, DELETED };

class HashTable {
private:
    Book table[TABLE_SIZE];
    SlotState state[TABLE_SIZE];
    int count;

    int hashFunction(int id) {
        return id % TABLE_SIZE;
    }

public:
    HashTable() {
        count = 0;
        for (int i = 0; i < TABLE_SIZE; i++)
            state[i] = EMPTY;
    }

    void addBook(Book b) {
        if (b.bookID <= 0) {
            cout << "Error: invalid ID.\n";
            return;
        }
        int h = hashFunction(b.bookID);
        int freeSlot = -1;
        for (int i = 0; i < TABLE_SIZE; i++) {
            int idx = (h + i) % TABLE_SIZE;
            if (state[idx] == EMPTY) {
                if (freeSlot == -1) freeSlot = idx;
                break;
            }
            if (state[idx] == DELETED) {
                if (freeSlot == -1) freeSlot = idx;
            } else if (table[idx].bookID == b.bookID) {
                cout << "Error: duplicate ID, book " << b.bookID << " already exists.\n";
                return;
            }
        }
        if (freeSlot == -1) {
            cout << "Error: table full.\n";
            return;
        }
        b.isAvailable = true;
        b.borrowedBy = 0;
        table[freeSlot] = b;
        state[freeSlot] = OCCUPIED;
        count++;
        cout << "Book " << b.bookID << " added at slot " << freeSlot << ".\n";
    }

    Book* searchBook(int id, int& slot) {
        slot = -1;
        int h = hashFunction(id);
        for (int i = 0; i < TABLE_SIZE; i++) {
            int idx = (h + i) % TABLE_SIZE;
            if (state[idx] == EMPTY)
                return nullptr;
            if (state[idx] == OCCUPIED && table[idx].bookID == id) {
                slot = idx;
                return &table[idx];
            }
        }
        return nullptr;
    }

    Book* searchBook(int id) {
        int slot;
        return searchBook(id, slot);
    }

    bool deleteBook(int id) {
        int slot;
        if (searchBook(id, slot) == nullptr)
            return false;
        state[slot] = DELETED;
        count--;
        return true;
    }

    void displayBooks() {
        cout << "\n--- Books ---\n";
        if (count == 0)
            cout << "The table is empty.\n";
        for (int i = 0; i < TABLE_SIZE; i++) {
            if (state[i] != OCCUPIED) continue;
            Book& b = table[i];
            cout << "Slot " << i << " | ID: " << b.bookID << " | " << b.title
                 << " | " << b.author << " | " << b.year << " | ";
            if (b.isAvailable)
                cout << "Available\n";
            else
                cout << "Borrowed by " << b.borrowedBy << "\n";
        }
        cout << "Slots: ";
        for (int i = 0; i < TABLE_SIZE; i++) {
            if (state[i] == EMPTY) cout << i << ":E ";
            else if (state[i] == OCCUPIED) cout << i << ":O ";
            else cout << i << ":D ";
        }
        cout << "\n";
    }
};

class DynamicMemberArray {
private:
    Member* arr;
    int size;
    int capacity;

    void resizeArray() {
        Member* newArr = new Member[capacity * 2];
        for (int i = 0; i < size; i++)
            newArr[i] = arr[i];
        delete[] arr;
        arr = newArr;
        cout << "Array resized: " << capacity << " -> " << capacity * 2 << "\n";
        capacity = capacity * 2;
    }

    int findIndex(int id) {
        for (int i = 0; i < size; i++)
            if (arr[i].memberID == id)
                return i;
        return -1;
    }

public:
    DynamicMemberArray() {
        capacity = 4;
        size = 0;
        arr = new Member[capacity];
    }

    ~DynamicMemberArray() {
        delete[] arr;
    }

    void addMember(int id, string name) {
        if (id <= 0) {
            cout << "Error: invalid ID.\n";
            return;
        }
        if (findIndex(id) != -1) {
            cout << "Error: duplicate ID, member " << id << " already exists.\n";
            return;
        }
        if (size == capacity)
            resizeArray();
        arr[size].memberID = id;
        arr[size].name = name;
        arr[size].borrowedCount = 0;
        size++;
        cout << "Member " << id << " added.\n";
    }

    Member* searchMember(int id) {
        int i = findIndex(id);
        if (i == -1)
            return nullptr;
        return &arr[i];
    }

    bool removeMember(int id) {
        int i = findIndex(id);
        if (i == -1)
            return false;
        for (int j = i; j < size - 1; j++)
            arr[j] = arr[j + 1];
        size--;
        return true;
    }

    void displayMembers() {
        cout << "\n--- Members ---\n";
        if (size == 0)
            cout << "No members.\n";
        for (int i = 0; i < size; i++)
            cout << "ID: " << arr[i].memberID << " | " << arr[i].name
                 << " | Borrowed: " << arr[i].borrowedCount << "\n";
        cout << "Size: " << size << " | Capacity: " << capacity << "\n";
    }
};

class CircularRequestQueue {
private:
    BorrowRequest arr[QUEUE_SIZE];
    int front;
    int rear;
    int count;

public:
    CircularRequestQueue() {
        front = 0;
        rear = -1;
        count = 0;
    }

    bool isEmpty() { return count == 0; }
    bool isFull() { return count == QUEUE_SIZE; }

    bool enqueue(BorrowRequest r) {
        if (isFull())
            return false;
        rear = (rear + 1) % QUEUE_SIZE;
        arr[rear] = r;
        count++;
        return true;
    }

    BorrowRequest dequeue() {
        BorrowRequest r = arr[front];
        front = (front + 1) % QUEUE_SIZE;
        count--;
        return r;
    }

    void displayPendingRequests() {
        cout << "\n--- Pending Requests ---\n";
        cout << "front = " << front << ", rear = " << rear << ", count = " << count << "\n";
        if (isEmpty())
            cout << "No pending requests.\n";
        for (int i = 0; i < count; i++) {
            int idx = (front + i) % QUEUE_SIZE;
            cout << i + 1 << ") [index " << idx << "] Member " << arr[idx].memberID
                 << " -> Book " << arr[idx].bookID << "\n";
        }
    }

    bool hasPendingForBook(int bookID) {
        for (int i = 0; i < count; i++)
            if (arr[(front + i) % QUEUE_SIZE].bookID == bookID)
                return true;
        return false;
    }

    bool hasPendingForMember(int memberID) {
        for (int i = 0; i < count; i++)
            if (arr[(front + i) % QUEUE_SIZE].memberID == memberID)
                return true;
        return false;
    }
};

void enqueueRequest(HashTable& books, DynamicMemberArray& members,
                    CircularRequestQueue& requests, int memberID, int bookID) {
    if (members.searchMember(memberID) == nullptr) {
        cout << "Error: member " << memberID << " not found.\n";
        return;
    }
    if (books.searchBook(bookID) == nullptr) {
        cout << "Error: book " << bookID << " not found.\n";
        return;
    }
    BorrowRequest r;
    r.memberID = memberID;
    r.bookID = bookID;
    if (!requests.enqueue(r)) {
        cout << "Error: queue full.\n";
        return;
    }
    cout << "Request added.\n";
}

void processNextRequest(HashTable& books, DynamicMemberArray& members,
                        CircularRequestQueue& requests) {
    if (requests.isEmpty()) {
        cout << "No pending requests.\n";
        return;
    }
    BorrowRequest r = requests.dequeue();
    cout << "Processing (member " << r.memberID << ", book " << r.bookID << ")\n";
    Member* m = members.searchMember(r.memberID);
    Book* b = books.searchBook(r.bookID);
    if (m == nullptr || b == nullptr) {
        cout << "Failed: member or book not found.\n";
        return;
    }
    if (!b->isAvailable) {
        cout << "Failed: book " << b->bookID << " is already borrowed by " << b->borrowedBy << ".\n";
        return;
    }
    b->isAvailable = false;
    b->borrowedBy = m->memberID;
    m->borrowedCount++;
    cout << "Success: book " << b->bookID << " borrowed by member " << m->memberID << ".\n";
}

void returnBook(HashTable& books, DynamicMemberArray& members, int bookID, int memberID) {
    Book* b = books.searchBook(bookID);
    Member* m = members.searchMember(memberID);
    if (b == nullptr || m == nullptr) {
        cout << "Error: book or member not found.\n";
        return;
    }
    if (b->isAvailable) {
        cout << "Error: book " << bookID << " is not borrowed.\n";
        return;
    }
    if (b->borrowedBy != memberID) {
        cout << "Error: book " << bookID << " is borrowed by " << b->borrowedBy
             << ", not by " << memberID << ".\n";
        return;
    }
    b->isAvailable = true;
    b->borrowedBy = 0;
    m->borrowedCount--;
    cout << "Book " << bookID << " returned successfully.\n";
}

void deleteBook(HashTable& books, CircularRequestQueue& requests, int bookID) {
    Book* b = books.searchBook(bookID);
    if (b == nullptr) {
        cout << "Error: book not found.\n";
        return;
    }
    if (!b->isAvailable) {
        cout << "Error: book is borrowed.\n";
        return;
    }
    if (requests.hasPendingForBook(bookID)) {
        cout << "Error: book has a pending request.\n";
        return;
    }
    books.deleteBook(bookID);
    cout << "Book " << bookID << " deleted.\n";
}

void removeMember(DynamicMemberArray& members, CircularRequestQueue& requests, int memberID) {
    Member* m = members.searchMember(memberID);
    if (m == nullptr) {
        cout << "Error: member not found.\n";
        return;
    }
    if (m->borrowedCount > 0) {
        cout << "Error: member has borrowed books.\n";
        return;
    }
    if (requests.hasPendingForMember(memberID)) {
        cout << "Error: member has a pending request.\n";
        return;
    }
    members.removeMember(memberID);
    cout << "Member " << memberID << " removed.\n";
}

int readInt(string msg) {
    int x;
    cout << msg;
    while (!(cin >> x)) {
        if (cin.eof()) return 0;
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Please enter a number: ";
    }
    cin.ignore(1000, '\n');
    return x;
}

int readID(string msg) {
    int id = readInt(msg);
    while (id <= 0 && !cin.eof()) {
        cout << "Error: invalid ID. IDs must be positive.\n";
        id = readInt(msg);
    }
    return id;
}

string readText(string msg) {
    string s;
    cout << msg;
    getline(cin, s);
    return s;
}

int main() {
    HashTable books;
    DynamicMemberArray members;
    CircularRequestQueue requests;

    int choice = -1;
    while (choice != 0) {
        cout << "\n========== LIBRARY MANAGEMENT SYSTEM ==========\n";
        cout << "1. Add Book              7. Search Member\n";
        cout << "2. Delete Book           8. Display All Members\n";
        cout << "3. Search Book           9. Add Borrowing Request\n";
        cout << "4. Display All Books    10. Process Next Request\n";
        cout << "5. Add Member           11. Display Pending Requests\n";
        cout << "6. Remove Member        12. Return Book\n";
        cout << "0. Exit\n";
        choice = readInt("Choice: ");

        if (choice == 1) {
            Book b;
            b.bookID = readID("Book ID: ");
            b.title = readText("Title: ");
            b.author = readText("Author: ");
            b.year = readInt("Year: ");
            books.addBook(b);
        } else if (choice == 2) {
            deleteBook(books, requests, readID("Book ID: "));
        } else if (choice == 3) {
            int slot;
            Book* b = books.searchBook(readID("Book ID: "), slot);
            if (b == nullptr)
                cout << "Book not found.\n";
            else
                cout << "Found at slot " << slot << ": " << b->title << " by " << b->author
                     << " (" << b->year << ")\n";
        } else if (choice == 4) {
            books.displayBooks();
        } else if (choice == 5) {
            int id = readID("Member ID: ");
            string name = readText("Name: ");
            members.addMember(id, name);
        } else if (choice == 6) {
            removeMember(members, requests, readID("Member ID: "));
        } else if (choice == 7) {
            Member* m = members.searchMember(readID("Member ID: "));
            if (m == nullptr)
                cout << "Member not found.\n";
            else
                cout << "Found: " << m->name << " | Borrowed: " << m->borrowedCount << "\n";
        } else if (choice == 8) {
            members.displayMembers();
        } else if (choice == 9) {
            int memberID = readID("Member ID: ");
            int bookID = readID("Book ID: ");
            enqueueRequest(books, members, requests, memberID, bookID);
        } else if (choice == 10) {
            processNextRequest(books, members, requests);
        } else if (choice == 11) {
            requests.displayPendingRequests();
        } else if (choice == 12) {
            int bookID = readID("Book ID: ");
            int memberID = readID("Member ID: ");
            returnBook(books, members, bookID, memberID);
        } else if (choice != 0) {
            cout << "Error: invalid choice.\n";
        }
    }
    cout << "Goodbye!\n";
    return 0;
}
