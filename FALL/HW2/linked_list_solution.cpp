// BLG 223E - Data Structures
// Homework 2 - Linked List of Class Objects Solution
// ----------------------------------------------------------------------------------
// Builds a singly linked list of `Employee` nodes from the CSV, applies operations
// (ADD / UPDATE / DELETE) on the list, and writes "linked_list_solution.csv".
//
// Implementation notes:
// - No STL containers are used (<string>, <fstream>, <sstream>, <iostream>, <ctime> only)
// - List preserves input order; new employees are appended at the tail
// - New IDs are (max_id + 1). Error messages match the spec.
//
// Build:  g++ -std=c++11 linked_list_solution.cpp -o linked_list_solution
// Run:    ./linked_list_solution hw1.csv operations.txt

#include <ctime>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

using namespace std;

class Employee {
private:
    int id;
    int salary;
    int department;
    Employee *next;

public:
    Employee() : id(0), salary(0), department(0), next(nullptr) {}
    Employee(int i, int s, int d) : id(i), salary(s), department(d), next(nullptr) {}

    int get_id() const { return id; }
    int get_salary() const { return salary; }
    int get_department() const { return department; }
    Employee* get_next() const { return next; }

    void set_id(int i) { id = i; }
    void set_salary(int s) { salary = s; }
    void set_department(int d) { department = d; }
    void set_next(Employee *n) { next = n; }
};

static bool parse_employee_row(const string &line, int &id, int &sal, int &dep) {
    string t[3]; int ti = 0;
    for (size_t i = 0; i < line.size(); ++i) {
        char c = line[i];
        if (c == ';') { if (ti < 2) ti++; continue; }
        if (ti <= 2) t[ti] += c;
    }
    if (t[0].empty() || t[1].empty() || t[2].empty()) return false;
    try { id = stoi(t[0]); sal = stoi(t[1]); dep = stoi(t[2]); } catch (...) { return false; }
    return true;
}

static bool parse_operation_line(const string &line, string &out_op, int &id, int &sal, int &dep) {
    string t[4]; int ti = 0;
    for (size_t i = 0; i < line.size(); ++i) {
        char c = line[i];
        if (c == ';') { if (ti < 3) ti++; continue; }
        if (ti <= 3) t[ti] += c;
    }
    out_op = t[0]; id = sal = dep = 0;
    if (out_op == "ADD") {
        if (t[1].empty() || t[2].empty()) return false;
        try { sal = stoi(t[1]); dep = stoi(t[2]); } catch (...) { return false; }
        return true;
    } else if (out_op == "UPDATE") {
        if (t[1].empty() || t[2].empty() || t[3].empty()) return false;
        try { id = stoi(t[1]); sal = stoi(t[2]); dep = stoi(t[3]); } catch (...) { return false; }
        return true;
    } else if (out_op == "DELETE") {
        if (t[1].empty()) return false;
        try { id = stoi(t[1]); } catch (...) { return false; }
        return true;
    }
    return false;
}

// Free entire list
static void free_list(Employee *&head) {
    Employee *p = head;
    while (p) { Employee *n = p->get_next(); delete p; p = n; }
    head = nullptr;
}

// Append node at tail in O(1) using tail pointer
static void append(Employee* &head, Employee* &tail, Employee *node) {
    if (!head) { head = tail = node; return; }
    tail->set_next(node);
    tail = node;
}

// Write list to CSV
static void write_csv(const char *filename, Employee *head) {
    fstream out(filename, ios::out);
    if (!out.is_open()) { cout << "output file cannot be opened\n"; return; }
    out << "Employee_ID;Salary;Department\n";
    for (Employee *p = head; p; p = p->get_next()) {
        out << p->get_id() << ";" << p->get_salary() << ";" << p->get_department() << "\n";
    }
    out.close();
}

int main(int argc, char *argv[]) {
    if (argc != 3) { cout << "invalid argument count\n"; return 1; }
    string data_file = argv[1];
    string ops_file  = argv[2];

    // Load list
    fstream data_fptr(data_file.c_str(), ios::in);
    if (!data_fptr.is_open()) { cout << "data file cannot be opened\n"; return 1; }
    string line;
    if (!getline(data_fptr, line)) { /* header or empty */ }
    Employee *head = nullptr, *tail = nullptr;
    int max_id = 0, size = 0;
    while (getline(data_fptr, line)) {
        int id, sal, dep;
        if (!parse_employee_row(line, id, sal, dep)) continue;
        if (id > max_id) max_id = id;
        append(head, tail, new Employee(id, sal, dep));
        size++;
    }
    data_fptr.close();

    // Process ops
    fstream op_fptr(ops_file.c_str(), ios::in);
    if (!op_fptr.is_open()) { cout << "operation file cannot be opened\n"; free_list(head); tail = nullptr; return 1; }
    while (getline(op_fptr, line)) {
        if (line.empty()) continue;
        string op; int id, sal, dep;
        if (!parse_operation_line(line, op, id, sal, dep)) { cout << "invalid operation has been obtained from operations file: " << line << "\n"; continue; }

        // clock_t start = clock();

        if (op == "ADD") {
            int new_id = max_id + 1;
            append(head, tail, new Employee(new_id, sal, dep));
            max_id = new_id; size++;
        } else if (op == "UPDATE") {
            bool found = false;
            for (Employee *p = head; p; p = p->get_next()) {
                if (p->get_id() == id) {
                    p->set_salary(sal);
                    p->set_department(dep);
                    found = true; break;
                }
            }
            if (!found) cout << "ERROR: An invalid ID to update\n";
        } else if (op == "DELETE") {
            if (size <= 0) { cout << "ERROR: There is no Employee\n"; continue; }
            Employee *p = head, *prev = nullptr;
            bool found = false;
            while (p) {
                if (p->get_id() == id) {
                    if (!prev) head = p->get_next();
                    else prev->set_next(p->get_next());
                    if (p == tail) tail = prev;
                    delete p; size--; found = true; break;
                }
                prev = p; p = p->get_next();
            }
            if (!found) cout << "ERROR: An invalid ID to delete\n";
        } else {
            cout << "invalid operation has been obtained from operations file: " << op << "\n";
        }

        // clock_t end = clock();
        // cout << op << ": linked list solution " << (double)(end - start) * 1000 / CLOCKS_PER_SEC << " milliseconds\n";
    }
    op_fptr.close();

    write_csv("linked_list_solution.csv", head);
    free_list(head); tail = nullptr;
    return 0;
}

