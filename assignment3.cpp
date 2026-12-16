#include <iostream>
#include <string>
#include <ctime>

using namespace std;

// Structure representing an Airport Check-in Passenger Record
struct Passenger {
    string recordID;
    string name;
    string flightDetails;
    int priority; // 1 = Highest, 2 = Medium, 3 = Normal
};

// Node for Singly Linked List (Part 1 & Part 2)
struct SNode {
    Passenger data;
    SNode* next;
    SNode(Passenger p) : data(p), next(nullptr) {}
};

// Node for Doubly Linked List (Part 3 Deque)
struct DNode {
    Passenger data;
    DNode* prev;
    DNode* next;
    DNode(Passenger p) : data(p), prev(nullptr), next(nullptr) {}
};

// ============================================================================
// MANDATORY PROGRAM IDENTIFICATION BANNER
// ============================================================================
void displayBanner() {
    time_t now = time(0);
    tm* ltm = localtime(&now);

    char dateStr[20];
    char timeStr[20];
    strftime(dateStr, sizeof(dateStr), "%d-%m-%Y", ltm);
    strftime(timeStr, sizeof(timeStr), "%I:%M:%S %p", ltm);

    cout << "========================================================\n";
    cout << "           DATA STRUCTURES AND ALGORITHMS\n";
    cout << "                    ASSIGNMENT 3\n\n";
    cout << "Student Name : Abdullah Nasar\n";
    cout << "Roll Number  : F24-0935\n";
    cout << "Date         : " << dateStr << "\n";
    cout << "Time         : " << timeStr << "\n";
    cout << "========================================================\n";
}

void printPassenger(const Passenger& p) {
    cout << "[" << p.recordID << " | " << p.name << " | " << p.flightDetails
         << " | Priority: " << p.priority << "]";
}

// ============================================================================
// PART 1: QUEUE USING A SINGLY LINKED LIST
// ============================================================================
class LinkedQueue {
private:
    SNode* frontNode;
    SNode* rearNode;
    int count;

public:
    LinkedQueue() : frontNode(nullptr), rearNode(nullptr), count(0) {}

    bool isEmpty() {
        return frontNode == nullptr;
    }

    int size() {
        return count;
    }

    void enqueue(Passenger p) {
        SNode* newNode = new SNode(p);
        if (isEmpty()) {
            frontNode = rearNode = newNode;
        } else {
            rearNode->next = newNode;
            rearNode = newNode;
        }
        count++;
    }

    bool dequeue(Passenger& removed) {
        if (isEmpty()) {
            cout << ">> Queue Underflow! Cannot dequeue from an empty queue.\n";
            return false;
        }
        SNode* temp = frontNode;
        removed = frontNode->data;
        frontNode = frontNode->next;
        if (frontNode == nullptr) {
            rearNode = nullptr;
        }
        delete temp;
        count--;
        return true;
    }

    void front() {
        if (isEmpty()) {
            cout << "Front: [Empty]\n";
        } else {
            cout << "Front: ";
            printPassenger(frontNode->data);
            cout << "\n";
        }
    }

    void rear() {
        if (isEmpty()) {
            cout << "Rear : [Empty]\n";
        } else {
            cout << "Rear : ";
            printPassenger(rearNode->data);
            cout << "\n";
        }
    }

    void display() {
        if (isEmpty()) {
            cout << "Queue is currently EMPTY.\n";
            return;
        }
        cout << "Queue (Front -> Rear) [Size: " << count << "]:\n";
        SNode* curr = frontNode;
        int pos = 1;
        while (curr != nullptr) {
            cout << "  " << pos++ << ". ";
            printPassenger(curr->data);
            cout << "\n";
            curr = curr->next;
        }
    }
};

// ============================================================================
// PART 2: PRIORITY QUEUE USING A SORTED SINGLY LINKED LIST
// ============================================================================
class SortedPriorityQueue {
private:
    SNode* head;

public:
    SortedPriorityQueue() : head(nullptr) {}

    bool isEmpty() {
        return head == nullptr;
    }

    // Maintains ascending priority (1 -> 2 -> 3) and FIFO order for ties (< instead of <=)
    void insert(Passenger p) {
        SNode* newNode = new SNode(p);
        if (head == nullptr || p.priority < head->data.priority) {
            newNode->next = head;
            head = newNode;
        } else {
            SNode* curr = head;
            while (curr->next != nullptr && curr->next->data.priority <= p.priority) {
                curr = curr->next;
            }
            newNode->next = curr->next;
            curr->next = newNode;
        }
    }

    bool serveNext(Passenger& served) {
        if (isEmpty()) return false;
        SNode* temp = head;
        served = head->data;
        head = head->next;
        delete temp;
        return true;
    }

    void display() {
        if (isEmpty()) {
            cout << "  [Priority Queue is Empty]\n";
            return;
        }
        SNode* curr = head;
        cout << "  HEAD -> ";
        while (curr != nullptr) {
            cout << "[" << curr->data.recordID << " (" << curr->data.name
                 << ", P" << curr->data.priority << ")] -> ";
            curr = curr->next;
        }
        cout << "NULL\n";
    }
};

// ============================================================================
// PART 3: DEQUE USING A DOUBLY LINKED LIST
// ============================================================================
class DoublyDeque {
private:
    DNode* frontNode;
    DNode* rearNode;

public:
    DoublyDeque() : frontNode(nullptr), rearNode(nullptr) {}

    bool isEmpty() {
        return frontNode == nullptr;
    }

    void insertFront(Passenger p) {
        DNode* newNode = new DNode(p);
        if (isEmpty()) {
            frontNode = rearNode = newNode;
        } else {
            newNode->next = frontNode;
            frontNode->prev = newNode;
            frontNode = newNode;
        }
    }

    void insertRear(Passenger p) {
        DNode* newNode = new DNode(p);
        if (isEmpty()) {
            frontNode = rearNode = newNode;
        } else {
            rearNode->next = newNode;
            newNode->prev = rearNode;
            rearNode = newNode;
        }
    }

    bool deleteFront(Passenger& removed) {
        if (isEmpty()) {
            cout << ">> Deque Underflow! Cannot delete from front.\n";
            return false;
        }
        DNode* temp = frontNode;
        removed = frontNode->data;
        frontNode = frontNode->next;
        if (frontNode == nullptr) {
            rearNode = nullptr;
        } else {
            frontNode->prev = nullptr;
        }
        delete temp;
        return true;
    }

    bool deleteRear(Passenger& removed) {
        if (isEmpty()) {
            cout << ">> Deque Underflow! Cannot delete from rear.\n";
            return false;
        }
        DNode* temp = rearNode;
        removed = rearNode->data;
        rearNode = rearNode->prev;
        if (rearNode == nullptr) {
            frontNode = nullptr;
        } else {
            rearNode->next = nullptr;
        }
        delete temp;
        return true;
    }

    void display() {
        if (isEmpty()) {
            cout << "  [Deque is Empty]\n";
            return;
        }
        DNode* curr = frontNode;
        cout << "  FRONT <-> ";
        while (curr != nullptr) {
            cout << "[" << curr->data.recordID << " (" << curr->data.name
                 << ", P" << curr->data.priority << ")] <-> ";
            curr = curr->next;
        }
        cout << "REAR\n";
    }
};

// ============================================================================
// PART 4: SEARCHING IN UNSORTED AND SORTED ARRAYS
// ============================================================================
void linearSearch(Passenger arr[], int n, string targetID) {
    int comparisons = 0;
    int foundIndex = -1;

    for (int i = 0; i < n; i++) {
        comparisons++;
        if (arr[i].recordID == targetID) {
            foundIndex = i;
            break;
        }
    }

    cout << "Linear Search for ID '" << targetID << "':\n";
    if (foundIndex != -1) {
        cout << "  Status      : FOUND at index " << foundIndex << " -> ";
        printPassenger(arr[foundIndex]);
        cout << "\n";
    } else {
        cout << "  Status      : NOT FOUND\n";
    }
    cout << "  Comparisons : " << comparisons << "\n\n";
}

void bubbleSortByID(Passenger arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j].recordID > arr[j + 1].recordID) {
                Passenger temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void binarySearch(Passenger arr[], int n, string targetID) {
    int low = 0;
    int high = n - 1;
    int comparisons = 0;
    int foundIndex = -1;
    int step = 1;

    cout << "Binary Search for ID '" << targetID << "':\n";
    while (low <= high) {
        int mid = low + (high - low) / 2;
        cout << "  Iteration " << step++ << " -> low = " << low
             << ", mid = " << mid << " (ID: " << arr[mid].recordID << ")"
             << ", high = " << high << "\n";

        comparisons++;
        if (arr[mid].recordID == targetID) {
            foundIndex = mid;
            break;
        } else if (arr[mid].recordID < targetID) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    if (foundIndex != -1) {
        cout << "  Status      : FOUND at sorted index " << foundIndex << " -> ";
        printPassenger(arr[foundIndex]);
        cout << "\n";
    } else {
        cout << "  Status      : NOT FOUND\n";
    }
    cout << "  Comparisons : " << comparisons << "\n\n";
}

// ============================================================================
// MAIN MENU-DRIVEN APPLICATION
// ============================================================================
int main() {
const int N = 8; // N = 8 + (35 mod 5) = 8
Passenger records[N] = {
{"3501", "Abdullah Nasar",  "PK-301 | ISB->KHI | Gate A2", 2},
{"3502", "Hamza Tariq",     "PK-785 | ISB->LHR | Gate B4", 3},
{"3503", "Ayesha Siddiqui", "PA-201 | ISB->DXB | Gate A1", 1},
{"3504", "Bilal Ahmed",     "ER-503 | ISB->JED | Gate C2", 2},
{"3505", "Zainab Malik",    "PK-451 | ISB->KDU | Gate A3", 3},
{"3506", "Usman Ghani",     "QR-615 | ISB->DOH | Gate B1", 1},
{"3507", "Fatima Noor",     "EK-613 | ISB->DXB | Gate B2", 2},
{"3508", "Kamran Khan",     "PK-309 | ISB->LHE | Gate A4", 3}
};
Passenger vipRecord = {"3599", "Tariq Mahmood (VIP)", "PK-785 | First Class | Gate B4", 1};
string existingSearchID = "3504";
string missingSearchID  = "3500";
int choice;
do {
cout << "\n";
displayBanner();
cout << "SYSTEM: Airport Check-in Counter (U = 5 | RR = 35 | N = 8)\n";
cout << "--------------------------------------------------------\n";
cout << "1. Part 1: Queue Using a Singly Linked List\n";
cout << "2. Part 2: Priority Queue Using a Sorted Linked List\n";
cout << "3. Part 3: Deque (Double-Ended Queue) Implementation\n";
cout << "4. Part 4: Linear Search & Binary Search on Records\n";
cout << "0. Exit Program\n";
cout << "--------------------------------------------------------\n";
cout << "Enter your choice: ";
cin >> choice;
if (choice == 1) {
cout << "\n--- PART 1: QUEUE USING A SINGLY LINKED LIST ---\n";
LinkedQueue q;
for (int i = 0; i < N; i++) {
q.enqueue(records[i]);
}
cout << "\n[Step 1 & 2] All 8 records enqueued in original order:\n";
q.display();
cout << "\n[Step 3 & 4] Dequeuing first 3 records one at a time:\n";
Passenger removed;
for (int i = 1; i <= 3; i++) {
if (q.dequeue(removed)) {
cout << "\nDequeue #" << i << " -> Served: ";
printPassenger(removed);
cout << "\n";
q.front();
q.rear();
cout << "Current Queue Size: " << q.size() << "\n";
}
}
cout << "\n[Step 5] Emptying remaining records and testing underflow:\n";
while (!q.isEmpty()) {
q.dequeue(removed);
cout << "Removed: " << removed.recordID << " (" << removed.name << ")\n";
}
q.display();
cout << "Attempting dequeue on empty queue:\n";
q.dequeue(removed);
} else if (choice == 2) {
cout << "\n--- PART 2: PRIORITY QUEUE USING SORTED LINKED LIST ---\n";
SortedPriorityQueue pq;
cout << "\n[Step 1 - 4] Inserting all 8 records individually:\n";
for (int i = 0; i < N; i++) {
cout << "Inserting ";
printPassenger(records[i]);
cout << ":\n";
pq.insert(records[i]);
pq.display();
}
cout << "\n[Step 5 & 6] Serving all records in priority order:\n";
Passenger served;
int order = 1;
while (pq.serveNext(served)) {
cout << "  Serve Order #" << order++ << ": ";
printPassenger(served);
cout << "\n";
}
} else if (choice == 3) {
cout << "\n--- PART 3: DEQUE IMPLEMENTATION ---\n";
DoublyDeque dq;
cout << "\n[Step 1] Inserting all 8 original records at REAR:\n";
for (int i = 0; i < N; i++) {
dq.insertRear(records[i]);
cout << "After insertRear(" << records[i].recordID << "):\n";
dq.display();
}
cout << "\n[Step 2] Inserting VIP record (3599) at FRONT:\n";
dq.insertFront(vipRecord);
dq.display();
Passenger removed;
cout << "\n[Step 3] Deleting most recently arrived original record from REAR:\n";
if (dq.deleteRear(removed)) {
cout << "Deleted from Rear: ";
printPassenger(removed);
cout << "\n";
}
dq.display();
cout << "\n[Step 5] Demonstrating deleteFront() and insertFront():\n";
if (dq.deleteFront(removed)) {
cout << "Deleted from Front: ";
printPassenger(removed);
cout << "\n";
}
dq.display();
cout << "Re-inserting VIP record at Front:\n";
dq.insertFront(vipRecord);
dq.display();
} else if (choice == 4) {
cout << "\n--- PART 4: LINEAR & BINARY SEARCH ---\n";
Passenger arr[N];
for (int i = 0; i < N; i++) arr[i] = records[i];
cout << "\n[Part 4A] Linear Search on Array:\n";
linearSearch(arr, N, existingSearchID);
linearSearch(arr, N, missingSearchID);
cout << "[Part 4B] Sorting Array in Ascending Order of Record ID...\n";
bubbleSortByID(arr, N);
cout << "Sorted Records: ";
for (int i = 0; i < N; i++) cout << arr[i].recordID << " ";
cout << "\n\n";
binarySearch(arr, N, existingSearchID);
binarySearch(arr, N, missingSearchID);
}
} while (choice != 0);
cout << "Exiting Airport Check-in Counter System. Goodbye!\n";
return 0;
}