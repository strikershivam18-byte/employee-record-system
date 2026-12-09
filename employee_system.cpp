// Employee Record Searching System
// Concepts: BST, Binary Search, Linear Search
#include <iostream>
#include <vector>
#include <string>
using namespace std;

struct Employee {
    int id;
    string name, dept;
    double salary;
};

struct Node {
    Employee emp;
    Node *left, *right;
    Node(Employee e) : emp(e), left(NULL), right(NULL) {}
};

// ---------- BST operations ----------
Node* insertNode(Node* root, Employee e, bool &ok) {
    if (!root) { ok = true; return new Node(e); }
    if (e.id < root->emp.id) root->left = insertNode(root->left, e, ok);
    else if (e.id > root->emp.id) root->right = insertNode(root->right, e, ok);
    else ok = false; // duplicate ID
    return root;
}

Node* searchBST(Node* root, int id) {
    if (!root || root->emp.id == id) return root;
    return id < root->emp.id ? searchBST(root->left, id)
                             : searchBST(root->right, id);
}

Node* minNode(Node* root) {
    while (root->left) root = root->left;
    return root;
}

Node* deleteNode(Node* root, int id, bool &ok) {
    if (!root) return NULL;
    if (id < root->emp.id) root->left = deleteNode(root->left, id, ok);
    else if (id > root->emp.id) root->right = deleteNode(root->right, id, ok);
    else {
        ok = true;
        if (!root->left) { Node* t = root->right; delete root; return t; }
        if (!root->right) { Node* t = root->left; delete root; return t; }
        Node* s = minNode(root->right);       // inorder successor
        root->emp = s->emp;
        root->right = deleteNode(root->right, s->emp.id, ok);
    }
    return root;
}

void inorder(Node* root, vector<Employee> &v) {
    if (!root) return;
    inorder(root->left, v);
    v.push_back(root->emp);
    inorder(root->right, v);
}

// ---------- Binary search on sorted array ----------
int binarySearch(const vector<Employee> &v, int id) {
    int lo = 0, hi = (int)v.size() - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (v[mid].id == id) return mid;
        if (v[mid].id < id) lo = mid + 1;
        else hi = mid - 1;
    }
    return -1;
}

// ---------- Linear search by name (BST is keyed by ID) ----------
void searchByName(Node* root, const string &name, bool &found) {
    if (!root) return;
    searchByName(root->left, name, found);
    if (root->emp.name == name) {
        cout << "ID: " << root->emp.id << " | " << root->emp.name << " | "
             << root->emp.dept << " | " << root->emp.salary << "\n";
        found = true;
    }
    searchByName(root->right, name, found);
}

void printEmp(const Employee &e) {
    cout << "ID: " << e.id << " | Name: " << e.name
         << " | Dept: " << e.dept << " | Salary: " << e.salary << "\n";
}

int main() {
    Node* root = NULL;
    int choice;
    do {
        cout << "\n===== EMPLOYEE RECORD SYSTEM =====\n"
             << "1. Add employee\n2. Search by ID (BST)\n"
             << "3. Search by ID (Binary Search)\n4. Search by name\n"
             << "5. Delete employee\n6. Display all (sorted)\n0. Exit\n"
             << "Choice: ";
        cin >> choice;

        if (choice == 1) {
            Employee e;
            cout << "ID: "; cin >> e.id;
            cout << "Name (no spaces, use _): "; cin >> e.name;
            cout << "Department: "; cin >> e.dept;
            cout << "Salary: "; cin >> e.salary;
            bool ok = false;
            root = insertNode(root, e, ok);
            cout << (ok ? "Employee added.\n" : "ID already exists!\n");
        }
        else if (choice == 2) {
            int id; cout << "Enter ID: "; cin >> id;
            Node* n = searchBST(root, id);
            if (n) printEmp(n->emp); else cout << "Not found.\n";
        }
        else if (choice == 3) {
            int id; cout << "Enter ID: "; cin >> id;
            vector<Employee> v;
            inorder(root, v);              // sorted by ID
            int pos = binarySearch(v, id);
            if (pos != -1) { cout << "Found at index " << pos << ": "; printEmp(v[pos]); }
            else cout << "Not found.\n";
        }
        else if (choice == 4) {
            string name; cout << "Enter name: "; cin >> name;
            bool found = false;
            searchByName(root, name, found);
            if (!found) cout << "Not found.\n";
        }
        else if (choice == 5) {
            int id; cout << "Enter ID: "; cin >> id;
            bool ok = false;
            root = deleteNode(root, id, ok);
            cout << (ok ? "Deleted.\n" : "Not found.\n");
        }
        else if (choice == 6) {
            vector<Employee> v;
            inorder(root, v);
            if (v.empty()) cout << "No records.\n";
            for (auto &e : v) printEmp(e);
        }
    } while (choice != 0);
    return 0;
}
