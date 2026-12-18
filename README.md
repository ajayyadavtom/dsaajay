# DSA Lab Programs — 1BCSL306

Data Structures Laboratory (1BCSL306), III Semester (VTU, Belagavi), Department of CSE,
East West College of Engineering, Bengaluru. Prepared by Anitha L, Assistant Professor.

All 12 experiments from the lab manual — Part A (A1–A6) and Part B (B1–B6) — written in C.
Every program in this repository was compiled with GCC and run successfully; the output of
each verified run is in `sample-output.txt` inside the program's folder.

## Programs

| No. | Experiment | Source | Output |
|-----|-----------|--------|--------|
| A1 | Library Book Management using structures and dynamic memory allocation (create, display, search, issue, return) | `A1-Library-Book-Management/LibraryBook.c` | `sample-output.txt` |
| A2 | Sparse Matrix processing – triplet representation, addition and transpose | `A2-Sparse-Matrix/SparseMatrix.c` | `sample-output.txt` |
| A3 | Menu-driven Stack of integers using array (push, pop, overflow/underflow, display) | `A3-Stack/Stack.c` | `sample-output.txt` |
| A4 | Printer Queue simulation using Queue data structure | `A4-Printer-Queue/PrinterQueue.c` | `sample-output.txt` |
| A5 | Polynomial representation and addition using Singly Circular Linked List with header nodes | `A5-Polynomial/Polynomial.c` | `sample-output.txt` |
| A6 | Binary Tree creation in level order and Preorder, Inorder, Postorder traversals | `A6-Binary-Tree/BinaryTree.c` | `sample-output.txt` |
| B1 | Infix to Postfix conversion with bracket and syntax validation | `B1-Infix-To-Postfix/InfixToPostfix.c` | `sample-output.txt` |
| B2 | Student Record Management using Singly Linked List | `B2-Student-Records/StudentLinkedList.c` | `sample-output.txt` |
| B3 | Machine Parts repository using Hash Table (add, remove, search) | `B3-Machine-Parts-Hash/MachinePartsHash.c` | `sample-output.txt` |
| B4 | Hierarchical data management using Binary Search Tree (insert, traverse, search) | `B4-Binary-Search-Tree/BinarySearchTree.c` | `sample-output.txt` |
| B5 | Employee records using an Indexing mechanism (add, search, remove, display by department) | `B5-Employee-Indexing/EmployeeIndexing.c` | `sample-output.txt` |
| B6 | City connectivity analysis using Graph (create, display, reachable cities, connectivity check) | `B6-City-Graph/CityGraph.c` | `sample-output.txt` |

## How to compile and run

Each program is a single C file with no external dependencies:

```bash
cd A3-Stack
gcc Stack.c -o stack
./stack
```

On Windows (MinGW / Code::Blocks / Dev-C++), open the `.c` file and build it, or:

```cmd
gcc Stack.c -o stack.exe
stack.exe
```

## Sample input

| Program | Input to try |
|---------|--------------|
| A1 | number of books `2`, then for each book: ID, title, author, price; then menu choice `6` to exit |
| A2 | `rows cols non-zero-count` and triplets `row col value` in row-major order, for matrix A and then B |
| A3 | menu `1` (push) with a value, `3` to display, `2` to pop, `4` to exit |
| A4 | menu `1` with a job ID, `3` to see the waiting count, `2` to process, `4` to exit |
| A5 | degree, number of terms, then `coefficient power` pairs for POLY1 and POLY2 |
| A6 | menu `1`, number of elements and the values in level order, then `2`, `3`, `4` for traversals |
| B1 | an infix expression without spaces, for example `(a+b)*c` |
| B2 | menu `1` to add a record (USN, name, semester, department), `2` to view, `6` to exit |
| B3 | menu `1` to add a part (part number, name, model number, description), `3` to search, `4` to exit |
| B4 | menu `1` to insert keys, `2` to display in order, `3` to search a key, `4` to exit |
| B5 | menu `1` to add an employee (emp no, name, designation, department), `4` to display by department |
| B6 | menu `1`: number of cities, city names, number of roads, then road pairs as city numbers |

## Note

A1 does not handle end of input: if the menu reads no choice it keeps printing `Invalid choice`.
Enter `6` to exit it normally.
