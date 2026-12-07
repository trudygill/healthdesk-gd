// HealthDesk GD: Digital Health Clinic Records (CIT234 Final Project)
// Enhanced Interactive Terminal UI (100% Portable Standard ASCII C++)
// Compile: g++ -std=c++11 -Wall main.cpp -o app      Run: .\app.exe (or ./app)

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// ---------- DATA STRUCTURES ----------
struct Visit
{
    string date;
    string reason;
    Visit *next;
};

struct Patient
{
    int id;
    string name;
    Visit *visitsHead;
    Visit *visitsTail;
    Patient *left;
    Patient *right;
};

struct QueueNode
{
    int patientId;
    QueueNode *next;
};

// ---------- Global State ----------
Patient *root = nullptr;
QueueNode *queueFront = nullptr;
QueueNode *queueRear = nullptr;
int patientCount = 0;
const int MAX_PATIENTS = 100;

// ---------- Input Helpers ----------
int getNumber(string prompt)
{
    int number;
    cout << prompt;
    while (!(cin >> number))
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "  [!] Please enter a valid whole number: ";
    }
    cin.ignore(1000, '\n');
    return number;
}

string getText(string prompt)
{
    string text;
    cout << prompt;
    getline(cin, text);
    return text;
}

// ---------- BST Core & Visuals ----------
Patient *searchPatient(Patient *node, int id)
{
    if (node == nullptr)
        return nullptr;
    if (id == node->id)
        return node;
    if (id < node->id)
        return searchPatient(node->left, id);
    return searchPatient(node->right, id);
}

Patient *insertPatient(Patient *node, Patient *newPatient)
{
    if (node == nullptr)
        return newPatient;
    if (newPatient->id < node->id)
        node->left = insertPatient(node->left, newPatient);
    else
        node->right = insertPatient(node->right, newPatient);
    return node;
}

// Visualizes the BST sideways (Right subtree on top, Root on left, Left subtree on bottom)
void printBSTVisual(Patient *node, string prefix = "", bool isLeft = false, bool isRoot = true)
{
    if (node == nullptr)
        return;

    if (node->right != nullptr)
    {
        printBSTVisual(node->right, prefix + (isRoot ? "    " : (isLeft ? "|   " : "    ")), false, false);
    }

    cout << prefix;
    if (isRoot)
    {
        cout << "[ROOT] ";
    }
    else
    {
        cout << (isLeft ? "`--(L)-- " : ".--(R)-- ");
    }
    cout << node->id << " (" << node->name << ")\n";

    if (node->left != nullptr)
    {
        printBSTVisual(node->left, prefix + (isRoot ? "    " : (isLeft ? "    " : "|   ")), true, false);
    }
}

int countVisits(Patient *p)
{
    int count = 0;
    for (Visit *cur = p->visitsHead; cur != nullptr; cur = cur->next)
        count++;
    return count;
}

void printTableRow(Patient *p)
{
    cout << "  | " << left << setw(6) << p->id
         << " | " << setw(22) << p->name.substr(0, 21)
         << " | " << setw(6) << countVisits(p) << " |\n";
}

void printInOrderTable(Patient *node)
{
    if (node == nullptr)
        return;
    printInOrderTable(node->left);
    printTableRow(node);
    printInOrderTable(node->right);
}

void fillArray(Patient *node, Patient *arr[], int &index)
{
    if (node == nullptr)
        return;
    fillArray(node->left, arr, index);
    arr[index++] = node;
    fillArray(node->right, arr, index);
}

// ---------- Sorting ----------
void insertionSort(Patient *arr[], int n)
{
    for (int i = 1; i < n; i++)
    {
        Patient *key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j]->name > key->name)
        {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// ---------- Queue Core & Visuals ----------
void enqueue(int id)
{
    QueueNode *node = new QueueNode{id, nullptr};
    if (queueRear == nullptr)
    {
        queueFront = queueRear = node;
    }
    else
    {
        queueRear->next = node;
        queueRear = node;
    }
}

int dequeue()
{
    if (queueFront == nullptr)
        return -1;
    QueueNode *old = queueFront;
    int id = old->patientId;
    queueFront = queueFront->next;
    if (queueFront == nullptr)
        queueRear = nullptr;
    delete old;
    return id;
}

bool isInQueue(int id)
{
    for (QueueNode *cur = queueFront; cur != nullptr; cur = cur->next)
    {
        if (cur->patientId == id)
            return true;
    }
    return false;
}

int getQueueLength()
{
    int count = 0;
    for (QueueNode *cur = queueFront; cur != nullptr; cur = cur->next)
        count++;
    return count;
}

// ---------- Menu Actions ----------
void registerPatient()
{
    if (patientCount >= MAX_PATIENTS)
    {
        cout << "  [!] Patient limit reached.\n";
        return;
    }
    int id = getNumber("  Patient ID (number): ");
    if (searchPatient(root, id) != nullptr)
    {
        cout << "  [!] ID " << id << " already exists in the BST.\n";
        return;
    }
    string name = getText("  Patient Name: ");

    Patient *p = new Patient{id, name, nullptr, nullptr, nullptr, nullptr};
    root = insertPatient(root, p);
    patientCount++;
    cout << "  [OK] Inserted " << name << " (ID " << id << ") into BST.\n";
}

void findPatientWithTrace()
{
    int id = getNumber("  Patient ID to search: ");
    cout << "  Tracing BST path: ";

    Patient *cur = root;
    int steps = 0;
    while (cur != nullptr)
    {
        steps++;
        cout << "[" << cur->id << "]";
        if (id == cur->id)
        {
            cout << " -> FOUND in " << steps << " comparison(s)!\n";
            cout << "  Patient: " << cur->name << " | Visits: " << countVisits(cur) << "\n";
            return;
        }
        else if (id < cur->id)
        {
            cout << " --(< go left)--> ";
            cur = cur->left;
        }
        else
        {
            cout << " --(> go right)--> ";
            cur = cur->right;
        }
    }
    cout << " -> NULL (Not found after " << steps << " step(s))\n";
}

void addVisit()
{
    int id = getNumber("  Patient ID: ");
    Patient *p = searchPatient(root, id);
    if (p == nullptr)
    {
        cout << "  [!] No patient with ID " << id << ".\n";
        return;
    }
    string date = getText("  Visit date (YYYY-MM-DD): ");
    string reason = getText("  Reason for visit: ");
    Visit *v = new Visit{date, reason, nullptr};

    if (p->visitsHead == nullptr)
    {
        p->visitsHead = p->visitsTail = v;
    }
    else
    {
        p->visitsTail->next = v;
        p->visitsTail = v;
    }
    cout << "  [OK] Appended visit to tail of " << p->name << "'s linked list (O(1)).\n";
}

void viewVisitsVisual()
{
    int id = getNumber("  Patient ID: ");
    Patient *p = searchPatient(root, id);
    if (p == nullptr)
    {
        cout << "  [!] No patient with ID " << id << ".\n";
        return;
    }

    cout << "\n  LINKED LIST: " << p->name << " (ID " << p->id << ")\n";
    if (p->visitsHead == nullptr)
    {
        cout << "  visitsHead -> NULL (No visits recorded)\n";
        return;
    }

    cout << "  visitsHead\n      |\n      v\n";
    for (Visit *cur = p->visitsHead; cur != nullptr; cur = cur->next)
    {
        cout << "  +------------------------------+\n";
        cout << "  | " << cur->date << " | " << left << setw(16) << cur->reason.substr(0, 16) << " |";
        if (cur == p->visitsTail)
            cout << " <- visitsTail";
        cout << "\n  +--------------+---------------+\n";
        cout << "                 | next\n                 v\n";
    }
    cout << "               NULL\n";
}

void bookAppointment()
{
    int id = getNumber("  Patient ID: ");
    Patient *p = searchPatient(root, id);
    if (p == nullptr)
    {
        cout << "  [!] Register patient first.\n";
        return;
    }
    if (isInQueue(id))
    {
        cout << "  [!] " << p->name << " is already waiting in line.\n";
        return;
    }
    enqueue(id);
    cout << "  [OK] Enqueued " << p->name << " at queueRear.\n";
}

void callNext()
{
    int id = dequeue();
    if (id == -1)
    {
        cout << "  [!] Queue is empty.\n";
        return;
    }
    Patient *p = searchPatient(root, id);
    cout << "  >>> NOW SERVING: " << p->name << " (ID " << id << ") <<<\n";
}

void viewQueueVisual()
{
    cout << "\n  APPOINTMENT QUEUE (FIFO):\n";
    if (queueFront == nullptr)
    {
        cout << "  queueFront -> [ EMPTY ] <- queueRear\n";
        return;
    }
    cout << "  FRONT -> ";
    for (QueueNode *cur = queueFront; cur != nullptr; cur = cur->next)
    {
        Patient *p = searchPatient(root, cur->patientId);
        cout << "[" << cur->patientId << ": " << p->name << "]";
        if (cur->next != nullptr)
            cout << " -> ";
    }
    cout << " <- REAR\n";
}

void listById()
{
    if (root == nullptr)
    {
        cout << "  [!] No patients registered.\n";
        return;
    }
    cout << "\n  IN-ORDER TRAVERSAL (Sorted by ID):\n";
    cout << "  +--------+------------------------+--------+\n";
    cout << "  | " << left << setw(6) << "ID" << " | " << setw(22) << "Patient Name" << " | " << setw(6) << "Visits" << " |\n";
    cout << "  +--------+------------------------+--------+\n";
    printInOrderTable(root);
    cout << "  +--------+------------------------+--------+\n";
}

void listByName()
{
    if (patientCount == 0)
    {
        cout << "  [!] No patients registered.\n";
        return;
    }
    Patient *arr[MAX_PATIENTS];
    int index = 0;
    fillArray(root, arr, index);
    insertionSort(arr, patientCount);

    cout << "\n  INSERTION SORT (Alphabetical by Name):\n";
    cout << "  +--------+------------------------+--------+\n";
    cout << "  | " << left << setw(6) << "ID" << " | " << setw(22) << "Patient Name" << " | " << setw(6) << "Visits" << " |\n";
    cout << "  +--------+------------------------+--------+\n";
    for (int i = 0; i < patientCount; i++)
    {
        printTableRow(arr[i]);
    }
    cout << "  +--------+------------------------+--------+\n";
}

void viewTreeDiagram()
{
    cout << "\n  BINARY SEARCH TREE STRUCTURE (Right=Top, Left=Bottom):\n";
    if (root == nullptr)
    {
        cout << "  (Empty Tree)\n";
        return;
    }
    printBSTVisual(root);
}

void loadSampleData()
{
    int ids[] = {1050, 1020, 1080, 1010, 1065};
    string names[] = {"Ava Charles", "Marcus Joseph", "Nia Baptiste", "Kemar Francis", "Tara Andrews"};
    for (int i = 0; i < 5; i++)
    {
        if (searchPatient(root, ids[i]) == nullptr && patientCount < MAX_PATIENTS)
        {
            Patient *p = new Patient{ids[i], names[i], nullptr, nullptr, nullptr, nullptr};
            root = insertPatient(root, p);
            patientCount++;
        }
    }
    Patient *ava = searchPatient(root, 1050);
    if (ava != nullptr && ava->visitsHead == nullptr)
    {
        Visit *v1 = new Visit{"2026-10-12", "Annual Checkup", nullptr};
        Visit *v2 = new Visit{"2026-11-28", "Blood Pressure", nullptr};
        v1->next = v2;
        ava->visitsHead = v1;
        ava->visitsTail = v2;
    }
    if (!isInQueue(1020))
        enqueue(1020);
    if (!isInQueue(1080))
        enqueue(1080);

    cout << "  [OK] Loaded 5 patients, 2 visits (ID 1050), and 2 queued appointments.\n";
}

// ---------- Status Banner ----------
void printStatusBanner()
{
    string nextUp = "None";
    if (queueFront != nullptr)
    {
        Patient *p = searchPatient(root, queueFront->patientId);
        if (p)
            nextUp = p->name + " (#" + to_string(p->id) + ")";
    }

    cout << "\n+----------------------------------------------------------+\n";
    cout << "|  HEALTHDESK GD  |  Patients: " << left << setw(3) << patientCount
         << " |  Waiting: " << setw(2) << getQueueLength() << "          |\n";
    cout << "|  Next in Queue: " << left << setw(40) << nextUp.substr(0, 39) << " |\n";
    cout << "+----------------------------------------------------------+\n";
}

// ---------- Main Loop ----------
int main()
{
    int choice = -1;
    while (choice != 0)
    {
        printStatusBanner();
        cout << "  1. Register patient (BST Insert)\n";
        cout << "  2. Search patient by ID (BST Search + Path Trace)\n";
        cout << "  3. Add visit (Linked List Tail Append)\n";
        cout << "  4. View visit history (Linked List Diagram)\n";
        cout << "  5. Book appointment (Queue Enqueue)\n";
        cout << "  6. Call next patient (Queue Dequeue)\n";
        cout << "  7. View appointment queue (FIFO Diagram)\n";
        cout << "  8. List patients by ID (In-Order Table)\n";
        cout << "  9. List patients by name (Insertion Sort Table)\n";
        cout << " 10. Visualize BST tree structure (ASCII Tree)\n";
        cout << " 11. Load sample data\n";
        cout << "  0. Exit\n";

        choice = getNumber("\n  Choose an option: ");
        cout << "\n";

        switch (choice)
        {
        case 1:
            registerPatient();
            break;
        case 2:
            findPatientWithTrace();
            break;
        case 3:
            addVisit();
            break;
        case 4:
            viewVisitsVisual();
            break;
        case 5:
            bookAppointment();
            break;
        case 6:
            callNext();
            break;
        case 7:
            viewQueueVisual();
            break;
        case 8:
            listById();
            break;
        case 9:
            listByName();
            break;
        case 10:
            viewTreeDiagram();
            break;
        case 11:
            loadSampleData();
            break;
        case 0:
            cout << "  Goodbye!\n";
            break;
        default:
            cout << "  [!] Invalid option.\n";
        }
    }
    return 0;
}