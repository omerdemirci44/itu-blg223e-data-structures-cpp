// BLG 223E - Data Structures
// Homework 3 - Binary Search Tree Solution (No STL containers; PRINT/HEIGHT supported)
// ----------------------------------------------------------------------------------
// Usage:
//   g++ -std=c++11 binary_tree_solution.cpp -o bt
//   ./bt <data_csv> <operations_file>
//
// Behavior (per spec):
// - CSV delimiter is ';' with header "Employee_ID;Salary;Department".
// - Operations (second test set): "ADD;salary;department", "UPDATE;id;salary;department", "DELETE;id".
// - Mini test set ONLY also uses: "PRINT" (preorder to console with a leading 'P' line) and
//   "HEIGHT" (prints "H <height>").
// - New employee IDs are always max_id + 1. Deleted IDs are NOT reused.
// - Exact error messages:
//     * "ERROR: An invalid ID to update"
//     * "ERROR: An invalid ID to delete"
//     * "ERROR: There is no Employee"
// - Output file (in-order): "output.csv"
//
// Notes:
// - No <vector>, <list>, <map>, or <stack>. We use a minimal manual stack implementation.
// - All allocations (Employee/Node) are freed. BinaryTree destructor releases the whole tree.

#include <iostream>
#include <fstream>
#include <string>
#include <ctime>

using namespace std;

// --------------------------- Domain Types ---------------------------

class Employee {
private:
    int id;
    int salary;
    int department;
public:
    Employee() : id(0), salary(0), department(0) {}
    Employee(int i, int s, int d) : id(i), salary(s), department(d) {}
    // Getters
    int get_id() const { return id; }
    int get_salary() const { return salary; }
    int get_department() const { return department; }
    // Setters
    void set_id(int i) { id = i; }
    void set_salary(int s) { salary = s; }
    void set_department(int d) { department = d; }
};

class Node {
private:
    Employee* employee;
    Node* left;
    Node* right;
public:
    explicit Node(Employee* e) : employee(e), left(nullptr), right(nullptr) {}
    Employee* get_employee() const { return employee; }
    Node* get_left()  const { return left; }
    Node* get_right() const { return right; }
    void set_left(Node* l)  { left = l; }
    void set_right(Node* r) { right = r; }
    ~Node() {
        // Free owned Employee first, then the node.
        delete employee;
    }
};

// --------------------------- Tiny stacks (no STL) ---------------------------

template <typename T>
class SimpleStack {
private:
    T* buf;
    int cap;
    int topi;
    void grow() {
        int ncap = (cap == 0 ? 8 : cap * 2);
        T* nbuf = new T[ncap];
        for (int i = 0; i < topi; ++i) nbuf[i] = buf[i];
        delete[] buf;
        buf = nbuf;
        cap = ncap;
    }
public:
    SimpleStack() : buf(nullptr), cap(0), topi(0) {}
    ~SimpleStack() { delete[] buf; }
    bool empty() const { return topi == 0; }
    void push(const T& v) { if (topi == cap) grow(); buf[topi++] = v; }
    T pop() { return buf[--topi]; }
    T& top() { return buf[topi - 1]; }
};

// --------------------------- Binary Search Tree ---------------------------

class BinaryTree {
private:
    Node* root;

    // Helper to find inorder successor parent (returns parent of successor and successor via refs)
    void find_successor(Node* start, Node*& succ_parent, Node*& succ) {
        succ_parent = start;
        succ = start->get_right();
        while (succ->get_left() != nullptr) {
            succ_parent = succ;
            succ = succ->get_left();
        }
    }

public:
    BinaryTree() : root(nullptr) {}
    ~BinaryTree() {
        // Post-order iterative free without STL:
        if (!root) return;
        SimpleStack<Node*> st;
        Node* curr = root;
        Node* last = nullptr;
        while (curr || !st.empty()) {
            if (curr) { st.push(curr); curr = curr->get_left(); }
            else {
                Node* peek = st.top();
                Node* r = peek->get_right();
                if (r && last != r) { curr = r; }
                else {
                    st.pop();
                    last = peek;
                    delete peek; // Node dtor also deletes its Employee
                }
            }
        }
        root = nullptr;
    }

    Node* get_root() const { return root; }

    // Insert by Employee->id; rejects duplicates silently
    void insert(Employee* e) {
        Node* n = new Node(e);
        if (!root) { root = n; return; }
        Node* p = root;
        while (true) {
            int pid = p->get_employee()->get_id();
            int id  = e->get_id();
            if (id < pid) {
                if (!p->get_left()) { p->set_left(n); return; }
                p = p->get_left();
            } else if (id > pid) {
                if (!p->get_right()) { p->set_right(n); return; }
                p = p->get_right();
            } else {
                // Duplicate; drop the new node to avoid memory leak
                delete n;
                return;
            }
        }
    }

    // Update salary/department of given id; exact error text if not found
    void update(int id, int salary, int department) {
        Node* p = root;
        while (p) {
            int pid = p->get_employee()->get_id();
            if (id < pid) p = p->get_left();
            else if (id > pid) p = p->get_right();
            else {
                p->get_employee()->set_salary(salary);
                p->get_employee()->set_department(department);
                return;
            }
        }
        cout << "ERROR: An invalid ID to update\n";
    }

    // Search returns Employee* if found, nullptr otherwise
    Employee* search(int id) const {
        Node* p = root;
        while (p) {
            int pid = p->get_employee()->get_id();
            if (id < pid) p = p->get_left();
            else if (id > pid) p = p->get_right();
            else return p->get_employee();
        }
        return nullptr;
    }

    // Remove node with given id (iterative; fixes parent links; frees node+employee)
    void remove(int id) {
        Node* parent = nullptr;
        Node* curr = root;

        // Find node
        while (curr && curr->get_employee()->get_id() != id) {
            parent = curr;
            if (id < curr->get_employee()->get_id()) curr = curr->get_left();
            else curr = curr->get_right();
        }
        if (!curr) { cout << "ERROR: An invalid ID to delete\n"; return; }

        // Case A: two children -> copy successor data then delete successor
        if (curr->get_left() && curr->get_right()) {
            Node* succ_parent = nullptr;
            Node* succ = nullptr;
            find_successor(curr, succ_parent, succ);
            // Copy data
            curr->get_employee()->set_id(succ->get_employee()->get_id());
            curr->get_employee()->set_salary(succ->get_employee()->get_salary());
            curr->get_employee()->set_department(succ->get_employee()->get_department());
            // Now delete successor node (has at most one right child)
            Node* repl = succ->get_right();
            if (succ_parent->get_left() == succ) succ_parent->set_left(repl);
            else succ_parent->set_right(repl);
            delete succ;
            return;
        }

        // Case B: 0 or 1 child
        Node* child = (curr->get_left()) ? curr->get_left() : curr->get_right();
        if (!parent) {
            // Deleting root
            if (child) {
                Node* old = root;
                root = child;
                old->set_left(nullptr);
                old->set_right(nullptr);
                delete old;
            } else {
                delete root;
                root = nullptr;
            }
        } else {
            if (parent->get_left() == curr) parent->set_left(child);
            else parent->set_right(child);
            curr->set_left(nullptr);
            curr->set_right(nullptr);
            delete curr;
        }
    }

    // Height in nodes (empty tree -> 0). Iterative (no recursion)
    int getHeight() const {
        if (!root) return 0;
        struct Entry { Node* n; int depth; };
        SimpleStack<Entry> st;
        st.push({root, 1});
        int h = 0;
        while (!st.empty()) {
            Entry e = st.pop();
            if (e.depth > h) h = e.depth;
            Node* L = e.n->get_left();
            Node* R = e.n->get_right();
            if (L) st.push({L, e.depth + 1});
            if (R) st.push({R, e.depth + 1});
        }
        return h;
    }

    // In-order write WITHOUT header (caller prints header once)
    void printToFile(ofstream &out) const {
        SimpleStack<Node*> st;
        Node* curr = root;
        while (curr || !st.empty()) {
            while (curr) { st.push(curr); curr = curr->get_left(); }
            curr = st.pop();
            Employee* e = curr->get_employee();
            out << e->get_id() << ";" << e->get_salary() << ";" << e->get_department() << "\n";
            curr = curr->get_right();
        }
    }

    // Pre-order print to console (one employee per line: id;salary;department)
    void printToConsole() const {
        if (!root) return;
        SimpleStack<Node*> st;
        st.push(root);
        while (!st.empty()) {
            Node* n = st.pop();
            Employee* e = n->get_employee();
            cout << e->get_id() << ";" << e->get_salary() << ";" << e->get_department() << "\n";
            if (n->get_right()) st.push(n->get_right());
            if (n->get_left())  st.push(n->get_left());
        }
    }
};

// --------------------------- Parsing helpers (no STL split) ---------------------------

static bool parse_employee_row(const string &line, int &id, int &sal, int &dep) {
    string a, b, c; int stage = 0;
    for (size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        if (ch == ';') { stage++; continue; }
        if (stage == 0) a += ch;
        else if (stage == 1) b += ch;
        else if (stage == 2) c += ch;
        else break;
    }
    if (a.empty() || b.empty() || c.empty()) return false;
    try { id = stoi(a); sal = stoi(b); dep = stoi(c); } catch (...) { return false; }
    return true;
}

static bool starts_with(const string& s, const char* kw) {
    for (size_t i = 0; kw[i] != '\0'; ++i) {
        if (i >= s.size() || s[i] != kw[i]) return false;
    }
    return true;
}

// --------------------------- Main ---------------------------

int main(int argc, char* argv[]) {
    if (argc != 3) { cout << "invalid argument count\n"; return 1; }
    string data_file = argv[1];
    string ops_file  = argv[2];

    // Load CSV
    ifstream data_in(data_file.c_str(), ios::in);
    if (!data_in.is_open()) { cout << "data file cannot be opened\n"; return 1; }
    string line;
    if (!getline(data_in, line)) { /* header or empty */ }

    BinaryTree bt;
    int max_id = 0;
    while (getline(data_in, line)) {
        if (line.empty()) continue;
        int id, sal, dep;
        if (!parse_employee_row(line, id, sal, dep)) continue;
        if (id > max_id) max_id = id;
        bt.insert(new Employee(id, sal, dep));
    }
    data_in.close();

    // Process operations
    ifstream ops_in(ops_file.c_str(), ios::in);
    if (!ops_in.is_open()) { cout << "operation file cannot be opened\n"; return 1; }

    while (getline(ops_in, line)) {
        if (line.empty()) continue;

        // Mini test commands without semicolons:
        if (starts_with(line, "PRINT")) {
            cout << "P\n";
            bt.printToConsole();               // preorder
            continue;
        }
        if (starts_with(line, "HEIGHT")) {
            cout << "H " << bt.getHeight() << "\n";
            continue;
        }

        // General ops (ADD/UPDATE/DELETE) with semicolons
        string t0, t1, t2, t3; int ti = 0;
        for (size_t i = 0; i < line.size(); ++i) {
            char ch = line[i];
            if (ch == ';') { if (ti < 3) ti++; continue; }
            if (ti == 0) t0 += ch;
            else if (ti == 1) t1 += ch;
            else if (ti == 2) t2 += ch;
            else if (ti == 3) t3 += ch;
        }

        if (t0 == "ADD") {
            if (t1.empty() || t2.empty()) { cout << "invalid operation has been obtained from operations file: " << line << "\n"; continue; }
            int sal, dep; try { sal = stoi(t1); dep = stoi(t2); } catch (...) { cout << "invalid operation has been obtained from operations file: " << line << "\n"; continue; }
            max_id += 1;
            bt.insert(new Employee(max_id, sal, dep));
        }
        else if (t0 == "UPDATE") {
            if (t1.empty() || t2.empty() || t3.empty()) { cout << "invalid operation has been obtained from operations file: " << line << "\n"; continue; }
            int id, sal, dep; try { id = stoi(t1); sal = stoi(t2); dep = stoi(t3); } catch (...) { cout << "invalid operation has been obtained from operations file: " << line << "\n"; continue; }
            bt.update(id, sal, dep);
        }
        else if (t0 == "DELETE") {
            if (t1.empty()) { cout << "invalid operation has been obtained from operations file: " << line << "\n"; continue; }
            int id; try { id = stoi(t1); } catch (...) { cout << "invalid operation has been obtained from operations file: " << line << "\n"; continue; }
            if (!bt.get_root()) {
                cout << "ERROR: There is no Employee\n";
            } else {
                Employee* e = bt.search(id);
                if (!e) { cout << "ERROR: An invalid ID to delete\n"; }
                else { bt.remove(id); }
            }
        }
        else {
            cout << "invalid operation has been obtained from operations file: " << line << "\n";
        }
    }
    ops_in.close();

    // Final in-order dump
    ofstream out("output.csv", ios::out);
    if (!out.is_open()) { cout << "output file cannot be opened\n"; return 0; }
    out << "Employee_ID;Salary;Department\n";
    bt.printToFile(out);
    out.close();

    return 0;
}


