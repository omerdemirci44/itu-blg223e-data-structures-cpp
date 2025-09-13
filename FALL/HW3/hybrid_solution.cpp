// BLG 223E - Data Structures
// Homework 3 - Hybrid Solution (Vector of Binary Search Trees)
// ----------------------------------------------------------------------------------
// Idea:
//   Partition employees by ID ranges (id / 5000), store each bucket in its own BST.
//   This keeps each tree smaller and operations reasonably fast without advanced balancing.
//   The final output is globally sorted by ID because buckets are monotonic and
//   each bucket is written in-order.
//
// Spec Compliance:
// - CSV delimiter: ';', header: "Employee_ID;Salary;Department"
// - Operations: "ADD;salary;department", "UPDATE;id;salary;department", "DELETE;id"
// - Error texts (must match exactly):
//     * "ERROR: An invalid ID to update"
//     * "ERROR: An invalid ID to delete"
//     * "ERROR: There is no Employee"
// - New IDs: always max_id + 1 (deleted IDs are not reused).
// - Output file: "output.csv" (sorted globally by ID).
//
// Build:  g++ -std=c++11 hybrid_solution.cpp -o hybrid
// Run:    ./hybrid <data_csv> <operations_file>
//
// Note: Uses <vector> but no other STL containers in the tree itself.

#include <iostream>
#include <fstream>
#include <string>
#include <vector>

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
    int get_id() const { return id; }
    int get_salary() const { return salary; }
    int get_department() const { return department; }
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
    Node* get_left()  const { return left;  }
    Node* get_right() const { return right; }
    void set_left(Node* l)  { left = l; }
    void set_right(Node* r) { right = r; }
    ~Node() { delete employee; }
};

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

class BinaryTree {
private:
    Node* root;

    void find_successor(Node* start, Node*& succ_parent, Node*& succ) {
        succ_parent = start;
        succ = start->get_right();
        while (succ->get_left() != nullptr) { succ_parent = succ; succ = succ->get_left(); }
    }

public:
    BinaryTree() : root(nullptr) {}
    ~BinaryTree() {
        if (!root) return;
        SimpleStack<Node*> st;
        Node* curr = root;
        Node* last = nullptr;
        while (curr || !st.empty()) {
            if (curr) { st.push(curr); curr = curr->get_left(); }
            else {
                Node* peek = st.top();
                Node* r = peek->get_right();
                if (r && last != r) curr = r;
                else { st.pop(); last = peek; delete peek; }
            }
        }
        root = nullptr;
    }

    Node* get_root() const { return root; }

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
            } else { delete n; return; } // reject duplicate
        }
    }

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

    void update(int id, int sal, int dep) {
        Node* p = root;
        while (p) {
            int pid = p->get_employee()->get_id();
            if (id < pid) p = p->get_left();
            else if (id > pid) p = p->get_right();
            else { p->get_employee()->set_salary(sal); p->get_employee()->set_department(dep); return; }
        }
        cout << "ERROR: An invalid ID to update\n";
    }

    bool remove_if_exists(int id) {
        Node* parent = nullptr;
        Node* curr = root;
        while (curr && curr->get_employee()->get_id() != id) {
            parent = curr;
            if (id < curr->get_employee()->get_id()) curr = curr->get_left();
            else curr = curr->get_right();
        }
        if (!curr) return false;

        if (curr->get_left() && curr->get_right()) {
            Node* succ_parent = nullptr; Node* succ = nullptr;
            find_successor(curr, succ_parent, succ);
            curr->get_employee()->set_id(succ->get_employee()->get_id());
            curr->get_employee()->set_salary(succ->get_employee()->get_salary());
            curr->get_employee()->set_department(succ->get_employee()->get_department());
            Node* repl = succ->get_right();
            if (succ_parent->get_left() == succ) succ_parent->set_left(repl);
            else succ_parent->set_right(repl);
            delete succ;
            return true;
        }
        Node* child = (curr->get_left()) ? curr->get_left() : curr->get_right();
        if (!parent) { // root delete
            if (child) {
                Node* old = root; root = child; old->set_left(nullptr); old->set_right(nullptr); delete old;
            } else { delete root; root = nullptr; }
        } else {
            if (parent->get_left() == curr) parent->set_left(child);
            else parent->set_right(child);
            curr->set_left(nullptr); curr->set_right(nullptr); delete curr;
        }
        return true;
    }

    void write_inorder(ofstream &out) const {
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
};

// --------------------------- Helpers ---------------------------

static bool parse_employee_row(const string &line, int &id, int &sal, int &dep) {
    string a, b, c; int stage = 0;
    for (size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        if (ch == ';') { stage++; continue; }
        if (stage == 0) a += ch; else if (stage == 1) b += ch; else if (stage == 2) c += ch; else break;
    }
    if (a.empty() || b.empty() || c.empty()) return false;
    try { id = stoi(a); sal = stoi(b); dep = stoi(c); } catch (...) { return false; }
    return true;
}

static int bucket_of(int id) { return id / 5000; }

// Ensure vector has at least (bucket+1) trees; return bucket index
static int ensure_bucket(vector<BinaryTree*> &forest, int bucket) {
    while ((int)forest.size() <= bucket) forest.push_back(new BinaryTree());
    return bucket;
}

// --------------------------- Main ---------------------------

int main(int argc, char* argv[]) {
    if (argc != 3) { cout << "invalid argument count\n"; return 1; }
    string data_file = argv[1], ops_file = argv[2];

    ifstream data_in(data_file.c_str(), ios::in);
    if (!data_in.is_open()) { cout << "data file cannot be opened\n"; return 1; }

    vector<BinaryTree*> forest;
    string line;
    if (!getline(data_in, line)) { /* header or empty */ }
    int max_id = 0;
    int total = 0;
    while (getline(data_in, line)) {
        if (line.empty()) continue;
        int id, sal, dep;
        if (!parse_employee_row(line, id, sal, dep)) continue;
        if (id > max_id) max_id = id;
        int b = ensure_bucket(forest, bucket_of(id));
        forest[b]->insert(new Employee(id, sal, dep));
        total++;
    }
    data_in.close();

    ifstream ops_in(ops_file.c_str(), ios::in);
    if (!ops_in.is_open()) { cout << "operation file cannot be opened\n"; 
        // free forest before exit
        for (size_t i = 0; i < forest.size(); ++i) delete forest[i];
        return 1; 
    }

    while (getline(ops_in, line)) {
        if (line.empty()) continue;
        string t0, t1, t2, t3; int ti = 0;
        for (size_t i = 0; i < line.size(); ++i) {
            char ch = line[i];
            if (ch == ';') { if (ti < 3) ti++; continue; }
            if (ti == 0) t0 += ch; else if (ti == 1) t1 += ch; else if (ti == 2) t2 += ch; else if (ti == 3) t3 += ch;
        }

        if (t0 == "ADD") {
            if (t1.empty() || t2.empty()) { cout << "invalid operation has been obtained from operations file: " << line << "\n"; continue; }
            int sal, dep; try { sal = stoi(t1); dep = stoi(t2); } catch (...) { cout << "invalid operation has been obtained from operations file: " << line << "\n"; continue; }
            max_id += 1;
            int b = ensure_bucket(forest, bucket_of(max_id));
            forest[b]->insert(new Employee(max_id, sal, dep));
            total++;
        }
        else if (t0 == "UPDATE") {
            if (t1.empty() || t2.empty() || t3.empty()) { cout << "invalid operation has been obtained from operations file: " << line << "\n"; continue; }
            int id, sal, dep; try { id = stoi(t1); sal = stoi(t2); dep = stoi(t3); } catch (...) { cout << "invalid operation has been obtained from operations file: " << line << "\n"; continue; }
            int b = bucket_of(id);
            if (b >= (int)forest.size()) { cout << "ERROR: An invalid ID to update\n"; continue; }
            forest[b]->update(id, sal, dep);
        }
        else if (t0 == "DELETE") {
            if (t1.empty()) { cout << "invalid operation has been obtained from operations file: " << line << "\n"; continue; }
            int id; try { id = stoi(t1); } catch (...) { cout << "invalid operation has been obtained from operations file: " << line << "\n"; continue; }
            if (total == 0) { cout << "ERROR: There is no Employee\n"; continue; }
            int b = bucket_of(id);
            if (b >= (int)forest.size() || !forest[b]->remove_if_exists(id)) { cout << "ERROR: An invalid ID to delete\n"; }
            else { total--; }
        }
        else {
            cout << "invalid operation has been obtained from operations file: " << line << "\n";
        }
    }
    ops_in.close();

    ofstream out("output.csv", ios::out);
    if (!out.is_open()) { cout << "output file cannot be opened\n"; 
        for (size_t i = 0; i < forest.size(); ++i) delete forest[i];
        return 0;
    }
    out << "Employee_ID;Salary;Department\n";
    for (size_t i = 0; i < forest.size(); ++i) forest[i]->write_inorder(out);
    out.close();

    for (size_t i = 0; i < forest.size(); ++i) delete forest[i];
    return 0;
}
