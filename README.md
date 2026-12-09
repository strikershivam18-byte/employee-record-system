# Employee Record Searching System (C++)
DSA project: Employee record searching system using BST and binary search (C++)
A console-based employee record management system written in **C++**, built as a Data Structures and Algorithms (DSA) project. It stores employee records in a **Binary Search Tree (BST)** and demonstrates **binary search** and **linear search**.

## Features

- Add a new employee (ID, name, department, salary)
- Search by ID using BST search
- Search by ID using binary search (on the sorted inorder array)
- Search by name using linear search (traversal)
- Delete an employee (handles leaf, one-child and two-children cases)
- Display all employees sorted by ID (inorder traversal)
- Duplicate ID detection

## Concepts Used

| Concept | Where it is used | Time complexity |
|---|---|---|
| Binary Search Tree | Insert, search, delete, inorder | O(log n) average, O(n) worst |
| Binary Search | Search on sorted vector from inorder traversal | O(log n) |
| Linear Search | Search by name | O(n) |
| Inorder Traversal | Produces records sorted by ID | O(n) |

## Project Structure

```
.
├── employee_system.cpp
└── README.md
```

## How to Run

```bash
g++ employee_system.cpp -o employee_system
./employee_system
```

On Windows, run `employee_system.exe` instead of `./employee_system`.

## Sample Menu

```
===== EMPLOYEE RECORD SYSTEM =====
1. Add employee
2. Search by ID (BST)
3. Search by ID (Binary Search)
4. Search by name
5. Delete employee
6. Display all (sorted)
0. Exit
```

## Notes

- Names and departments are read without spaces. Use an underscore, for example `Rahul_Sharma`.
- The BST is keyed by employee ID. In the worst case (IDs inserted in sorted order) the tree becomes skewed and operations take O(n). A self-balancing tree such as an AVL tree can fix this.
- Data is stored in memory only and is lost when the program exits.

## Future Improvements

- Save and load records from a file
- Replace BST with an AVL tree
- Search by department and salary range
- Update existing employee details

## Author

Shivam Kumar
