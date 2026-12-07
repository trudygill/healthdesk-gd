# HealthDesk GD: Digital Health Clinic Records

* **Live Web App:** https://trudygill.github.io/healthdesk-gd/
* **GitHub Repository:** https://github.com/trudygill/healthdesk-gd

---

## Cover Page

| Field | Details |
| :--- | :--- |
| **Course** | CIT234 Data Structures and Algorithms |
| **Project title** | HealthDesk GD: Digital Health Clinic Records |
| **Chosen topic** | Digital Health Clinic Records System |
| **Student name** | Trudy Gill |
| **Programming language** | C++ (and HTML/JS for the web demo) |

---

## 1. Introduction

In Grenada, community health centres and medical stations serve residents across every parish. Many of these clinics still rely on paper folders, handwritten logbooks, and numbered slips to check patients in and record their medical visits. As Grenada continues moving public services online, simple digital tools at the clinic front desk can save time for both nurses and patients.

I chose this topic because long waiting times and misplaced paper files are common issues at busy local clinics. When receptionists have to search through filing cabinets just to find a patient's folder or keep track of who arrived first on paper, check-in slows down for everyone.

**HealthDesk GD** is a clinic records and front-desk application built in C++ (with a live browser demo hosted on GitHub Pages). It lets clinic staff register patients, log medical visits, manage a waiting room line, and view sorted patient lists. The rest of this report explains the problem, the data structures and algorithms used, their Big O complexity, and how the program works.

---

## 2. Problem Statement

* **The problem:** Clinic staff do not have a quick way to look up returning patients by ID, add new visit notes in order, and track the waiting room line fairly without using paper.
* **Who it affects:** Clinic receptionists, nurses, doctors, and patients visiting district health centres and outpatient clinics in Grenada.
* **How it is handled today:** Patient details and visit notes are written in paper folders or ledger books, and waiting order is tracked using sign-in sheets or physical number slips.
* **Why that is not good enough:** Flipping through paper files wastes time during busy morning hours, handwritten records can be lost or misfiled, sorting patient lists by name takes too long, and manual line tracking can cause mix-ups over who is next.

---

## 3. Proposed Solution

**HealthDesk GD** replaces paper logbooks with an interactive digital desk system. Receptionists can search or register patients by ID, add new visit notes to a patient's file, check patients into a waiting line, and print sorted patient lists in seconds.

* **Users:** Clinic receptionists, nurses, and doctors.
* **Main features:**
  * Register new patients with a unique ID number.
  * Search for a patient by ID and see the search path through the tree.
  * Add a new medical visit (date and reason) and view a patient's visit history from oldest to newest.
  * Book an appointment by adding a patient to the waiting queue and call the next patient in line.
  * List all patients sorted by ID or alphabetically by name.
  * Display visual diagrams of the tree, linked list, and queue in the terminal.

---

## 4. Data Structures

| Data structure | What it stores in my app | Feature(s) that use it | Why I chose it | Alternative I considered |
| :--- | :--- | :--- | :--- | :--- |
| **Binary Search Tree (BST)** | Registered `Patient` records, ordered by integer `id`. | Registering patients, searching by ID, listing patients by ID, tree diagram. | Gives fast $O(\log n)$ average search and insert by ID while keeping IDs sorted automatically. | **Unsorted array:** searching by ID would require checking every patient one by one ($O(n)$). |
| **Singly Linked List** | `Visit` nodes (`date`, `reason`, `next`) attached to each patient. | Adding a visit, viewing a patient's visit history. | Each patient has a different number of visits. Using `visitsHead` and `visitsTail` pointers lets us add new visits at the end in $O(1)$ time. | **Fixed-size array per patient:** wastes space for patients with few visits and fills up for frequent patients. |
| **Linked Queue** | `QueueNode` items holding the `patientId` of patients waiting to be seen. | Booking an appointment (`enqueue`), calling the next patient (`dequeue`), viewing the queue. | Enforces First-In, First-Out (FIFO) fairness with $O(1)$ add and remove operations and no fixed size limit. | **Standard array:** removing from the front would require shifting every waiting patient forward ($O(n)$). |
| **Pointer Array** | A temporary array of `Patient*` pointers copied from the BST. | Listing patients alphabetically by name. | Lets us sort patients by name without changing the ID-based order of the Binary Search Tree. | **A second BST sorted by name:** uses double the memory and is harder to keep updated. |

### Explanation of Choices

Each data structure fits a specific job in the clinic. The **Binary Search Tree** stores patients by ID so staff can look up records quickly and print ID-sorted lists using an in-order traversal. Since patients visit the clinic a different number of times, a **Singly Linked List** with both head and tail pointers lets us attach new visits to the end in $O(1)$ time while keeping them in date order. Finally, the waiting room needs to be first-come, first-served, so a **Linked Queue** works best because patients join at the back (`queueRear`) and leave from the front (`queueFront`) in $O(1)$ time.

---

## 5. Algorithms

### Algorithm 1: Binary Search Tree (BST) Search and Insert

* **Purpose in my app:** Finds a patient record by ID or places a new patient into the right spot in the tree.
* **Data structure(s) it works on:** Binary Search Tree of `Patient` nodes.
* **How it works:** Starting at the `root`, it compares the target ID with the current node's ID. If they match, it returns that patient. If the target ID is smaller, it moves to the `left` child; if larger, it moves to the `right` child. When inserting, it follows the same path until it hits an empty (`nullptr`) spot and attaches the new patient there.
* **Pseudocode:**

```text
FUNCTION searchPatient(node, targetId):
    IF node == NULL OR node.id == targetId:
        RETURN node
    IF targetId < node.id:
        RETURN searchPatient(node.left, targetId)
    ELSE:
        RETURN searchPatient(node.right, targetId)

FUNCTION insertPatient(node, newPatient):
    IF node == NULL:
        RETURN newPatient
    IF newPatient.id < node.id:
        node.left = insertPatient(node.left, newPatient)
    ELSE:
        node.right = insertPatient(node.right, newPatient)
    RETURN node
```

* **Example run:** If `root` is `1050` (Ava Charles) with left child `1020` (Marcus Joseph) and right child `1080` (Nia Baptiste), searching for `1010` starts at `1050` ($1010 < 1050$, go left), checks `1020` ($1010 < 1020$, go left), and reaches `nullptr` (not found). Inserting `1010` places it as the left child of `1020`.

---

### Algorithm 2: Insertion Sort

* **Purpose in my app:** Sorts the patient list alphabetically by name.
* **Data structure(s) it works on:** An array of `Patient*` pointers copied from the BST.
* **How it works:** Starting at the second element (`i = 1`), it picks `key = arr[i]` and compares its name backward against the sorted elements to its left. Any patient with a name that comes later in the alphabet is shifted one spot to the right until `key` drops into its sorted position.
* **Pseudocode:**

```text
FUNCTION insertionSort(arr, n):
    FOR i = 1 TO n - 1:
        key = arr[i]
        j = i - 1
        WHILE j >= 0 AND arr[j].name > key.name:
            arr[j + 1] = arr[j]
            j = j - 1
        arr[j + 1] = key
```

* **Example run:**
  * **Input:** `[Ava Charles, Marcus Joseph, Nia Baptiste, Kemar Francis, Tara Andrews]`
  * `i = 1` (`Marcus Joseph`): stays at index 1.
  * `i = 2` (`Nia Baptiste`): stays at index 2.
  * `i = 3` (`Kemar Francis`): shifts `Nia Baptiste` and `Marcus Joseph` right; inserts `Kemar Francis` at index 1.
  * `i = 4` (`Tara Andrews`): stays at index 4.
  * **Output:** `[Ava Charles, Kemar Francis, Marcus Joseph, Nia Baptiste, Tara Andrews]`

---

### Algorithm 3: In-Order Traversal

* **Purpose in my app:** Lists all patients in ascending ID order and copies `Patient*` pointers into an array before sorting by name.
* **Data structure(s) it works on:** Binary Search Tree of `Patient` nodes.
* **How it works:** Recursively visits the left subtree, processes the current node, and then visits the right subtree.
* **Pseudocode:**

```text
FUNCTION printInOrder(node):
    IF node == NULL:
        RETURN
    printInOrder(node.left)
    PRINT node.id, node.name
    printInOrder(node.right)
```

* **Example run:** With root `1050`, left subtree `{1020, 1010}`, and right subtree `{1080, 1065}`, the traversal prints: `1010`, `1020`, `1050`, `1065`, `1080`.

---

## 6. Complexity Analysis

*($n$ = number of patients, $m$ = number of visits for one patient, $h$ = height of the BST)*

| Operation or algorithm | Data structure | Time complexity | Space complexity | Justification from my implementation |
| :--- | :--- | :--- | :--- | :--- |
| **Search / Insert patient by ID** | Binary Search Tree | $O(\log n)$ avg, $O(n)$ worst | $O(h)$ | Each step moves one level down the tree. Balanced IDs give $h \approx \log_2 n$; sorted IDs entered in a row form a single chain of height $n$. |
| **Add a visit (`addVisit`)** | Singly Linked List | $O(1)$ | $O(1)$ | Uses a `visitsTail` pointer on each patient, so adding a visit at the end takes one step without looping. |
| **View visit history (`viewVisits`)** | Singly Linked List | $O(m)$ | $O(1)$ | Loops from `visitsHead` to `nullptr` once, visiting all $m$ visits for that patient. |
| **Book / Call next (`enqueue` / `dequeue`)** | Linked Queue | $O(1)$ | $O(1)$ | Uses `queueFront` and `queueRear` pointers to add at the back and remove from the front without shifting elements. |
| **List patients by name (`listByName`)** | BST + Pointer Array (Insertion Sort) | $O(n^2)$ worst, $O(n)$ best | $O(n)$ | Copies $n$ pointers into `arr[MAX_PATIENTS]` and runs nested loops in `insertionSort`. |

### Discussion

The slowest operation is **listing patients by name (`listByName`)** at $O(n^2)$ worst case. If the patient list grew 10 times larger (from 100 to 1,000 patients), $O(1)$ actions like adding a visit or calling the next patient would stay just as fast, and a balanced BST search would only go from about 7 steps to 10 steps. However, Insertion Sort would take up to 100 times more comparisons. Also, if IDs are entered in strict numerical order (`1001, 1002, 1003...`), the BST becomes unbalanced ($O(n)$ search). Using a self-balancing AVL tree would keep searches fast no matter what order IDs are added.

### Sorting Comparison

I compared **Insertion Sort** and **Merge Sort** for sorting patient names:

* **Insertion Sort** takes $O(n^2)$ time in the worst case, $O(n)$ when nearly sorted, and $O(1)$ extra space.
* **Merge Sort** takes $O(n \log n)$ time in all cases, but uses $O(n)$ extra memory for temporary arrays.

I used **Insertion Sort** because the clinic array holds at most 100 patients (`MAX_PATIENTS = 100`), so it runs almost instantly, needs no extra memory, and is straightforward to write and explain.

---

## 7. Implementation

* **Language and tools:** C++11 (`g++` compiler), Visual Studio Code, Windows Command Prompt, and GitHub Pages (HTML/JavaScript web demo).
* **Program structure:**
  * `main.cpp`: Main C++ terminal application containing:
    * **Structs:** `Visit`, `Patient`, and `QueueNode`.
    * **BST functions:** `searchPatient()`, `insertPatient()`, `printInOrderTable()`, `printBSTVisual()`, and `fillArray()`.
    * **Sorting and Queue functions:** `insertionSort()`, `enqueue()`, `dequeue()`, and `isInQueue()`.
    * **Menu and UI functions:** `renderDashboard()`, `registerPatient()`, `findPatientWithTrace()`, `addVisit()`, `viewVisitsVisual()`, `bookAppointment()`, `callNext()`, `viewQueueVisual()`, `listById()`, `listByName()`, and `loadSampleData()`.
  * `index.html`: Browser version of the clinic front desk hosted on GitHub Pages.

### Challenges

Mixing `cin >> number` with `getline()` caused input prompts to skip because leftover newline characters stayed in the input buffer. I fixed this by creating `getNumber()` and `getText()` helper functions that clear the buffer with `cin.ignore()`. Also, Unicode box characters and ANSI color codes printed as strange symbols in Windows Command Prompt, so I switched to standard ASCII borders and Windows console colors (`SetConsoleTextAttribute`).

---

## 8. Limitations and Future Improvements

* **Limitations:**
  * All data is stored in RAM while the program runs, so closing the app clears any newly entered patients or visits.
  * The name-sorting array is capped at 100 patients (`MAX_PATIENTS = 100`), and the BST does not self-balance if IDs are entered in order.
  * There are no user logins to separate receptionists from doctors.
* **Future improvements:**
  * Save and load patient records to a CSV or text file using `<fstream>` so data persists after closing the app.
  * Upgrade the BST to a self-balancing AVL tree so search stays $O(\log n)$ even with sequential IDs.
  * Add a function to delete a patient record and support priority triage for emergency cases.
* **Real-world use:** Using this in a real Grenadian clinic would require approval from the Ministry of Health, standardized patient ID numbers across clinics, password protection and encryption for patient privacy, and basic staff training.

---

## 9. Conclusion

**HealthDesk GD** solves the slow record lookups, messy paper visit logs, and manual line tracking found in busy community clinics. By combining a **Binary Search Tree** for fast ID search, **Singly Linked Lists** with tail pointers for $O(1)$ visit logging, a **Linked Queue** for fair waiting-room order, and **Insertion Sort** for alphabetical rosters, the app shows how choosing the right data structure improves each clinic task. Building this project gave me practical experience with pointers, dynamic memory, recursion, and analyzing Big O trade-offs.

---


## AI Use Log

| # | AI tool | Prompt (copied exactly) | What I used from the response | Where I used it (report section or code file) |
| :--- | :--- | :--- | :--- | :--- |
| 1 | Gemini | "this is the code for my data strcutres final project. should we do an app or an interactice gui in the command line?" | Advice on keeping the project as a zero-dependency C++ CLI and adding a status banner and sample data. | `main.cpp` and Section 7 |
| 2 | Gemini | "how to do it in the command line?" | ASCII tree, linked list, and queue printing functions for the terminal. | `main.cpp` (`printBSTVisual`, `viewVisitsVisual`, `viewQueueVisual`) |
| 3 | Gemini | "what is all this weird text and symbols?" | Explanation of Windows Command Prompt encoding and ANSI symbol issues, plus the ASCII fix. | `main.cpp` and Section 7 (Challenges) |
| 4 | Gemini | "can we make the ui more interactive and pretty ?" | Windows console color helper (`SetConsoleTextAttribute`) and arrow-key menu navigation (`_getch()`). | `main.cpp` (`renderDashboard`, `setColor`) |
| 5 | Gemini | "can we build a simple app that is interactive?" / "the goal is not to demo the strcutres but it should be an interactive app" | Standalone `index.html` web demo using the same BST, Linked List, Queue, and Insertion Sort logic. | `index.html` and Section 7 |
| 6 | Gemini | "give me a name and descripton for github" | GitHub repository name (`healthdesk-gd`) and short summary. | Cover Page and Appendix A |
| 7 | Gemini | "Complete this document" / "so i am doing the report as a read me. update accordingly" / "all that sounds too complicated and too AI. Also i want everything in one document so i can copy and paste accordingly" / "everything should be in markdown" | Formatting and simplifying the report sections into a single Markdown file (`README.md`). | `README.md` (Sections 1–9) |
