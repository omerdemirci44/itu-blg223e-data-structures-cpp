// BLG 223E - Data Structures
// Homework 2 - Array of Class Objects Solution
// ----------------------------------------------------------------------------------
// Reads an employee CSV (semicolon-separated) and an operations TXT file.
// Loads all employees into a dynamically-sized array of `Employee` objects,
// executes operations (ADD / UPDATE / DELETE) on the array, and finally writes
// the resulting array to "array_solution.csv".
//
// Implementation notes:
// - No STL containers are used here (only <string>, <fstream>, <sstream>, <iostream>, <ctime>)
// - CSV delimiter is ';' and the header must be "Employee_ID;Salary;Department"
// - New employee IDs are (max_id + 1); deleted IDs are *not* reused
// - Error messages match the spec exactly.
//
// Build:  g++ -std=c++11 array_solution.cpp -o array_solution
// Run:    ./array_solution hw1.csv operations.txt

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

// Rewind a stream to the beginning
static void rewind_in(fstream &f) {
    f.clear();
    f.seekg(0, ios::beg);
}

// Split "a;b;c" into 3 integers (id, salary, dept); returns false on parse failure
static bool parse_employee_row(const string &line, int &id, int &sal, int &dep) {
    string t[3];
    int ti = 0;
    for (size_t i = 0; i < line.size(); ++i) {
        char c = line[i];
        if (c == ';') {
            if (ti < 2) ti++;
            continue;
        }
        if (ti <= 2) t[ti] += c;
    }
    if (t[0].empty() || t[1].empty() || t[2].empty()) return false;
    try {
        id  = stoi(t[0]);
        sal = stoi(t[1]);
        dep = stoi(t[2]);
    } catch (...) { return false; }
    return true;
}

// Parse operation line and fill out arguments as needed
static bool parse_operation_line(const string &line, string &out_op, int &id, int &sal, int &dep) {
    string t[4];
    int ti = 0;
    for (size_t i = 0; i < line.size(); ++i) {
        char c = line[i];
        if (c == ';') { if (ti < 3) ti++; continue; }
        if (ti <= 3) t[ti] += c;
    }
    out_op = t[0];
    id = sal = dep = 0;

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

// Count employees and compute maximum ID from the CSV
static void scan_employees(fstream &data, int &out_count, int &out_max_id) {
    rewind_in(data);
    string line;
    out_count = 0;
    out_max_id = 0;
    if (!getline(data, line)) return; // header
    while (getline(data, line)) {
        if (line.empty()) continue;
        int id, sal, dep;
        if (parse_employee_row(line, id, sal, dep)) {
            out_count++;
            if (id > out_max_id) out_max_id = id;
        }
    }
}

// Load employees into a newly allocated array (size = out_count)
static Employee* load_employees(fstream &data, int &out_count, int &out_max_id) {
    scan_employees(data, out_count, out_max_id);
    rewind_in(data);

    string header;
    if (!getline(data, header)) return nullptr;
    if (out_count == 0) return nullptr;

    Employee *arr = new Employee[out_count];
    int i = 0;
    string line;
    while (getline(data, line)) {
        int id, sal, dep;
        if (!parse_employee_row(line, id, sal, dep)) continue;
        arr[i++] = Employee(id, sal, dep);
        if (i == out_count) break;
    }
    return arr;
}

// Write array to CSV with header
static void write_csv(const char *filename, Employee *arr, int size) {
    fstream out(filename, ios::out);
    if (!out.is_open()) { cout << "output file cannot be opened\n"; return; }
    out << "Employee_ID;Salary;Department\n";
    for (int i = 0; i < size; ++i) {
        out << arr[i].get_id() << ";" << arr[i].get_salary() << ";" << arr[i].get_department() << "\n";
    }
    out.close();
}

// --- Operations on array ---
static void op_add(Employee* &arr, int &size, int &max_id, int sal, int dep) {
    Employee *new_arr = new Employee[size + 1];
    for (int i = 0; i < size; ++i) new_arr[i] = arr[i];
    int new_id = max_id + 1;
    new_arr[size] = Employee(new_id, sal, dep);
    delete[] arr;
    arr = new_arr;
    size += 1;
    max_id = new_id;
}

static void op_update(Employee *arr, int size, int id, int sal, int dep) {
    for (int i = 0; i < size; ++i) {
        if (arr[i].get_id() == id) {
            arr[i].set_salary(sal);
            arr[i].set_department(dep);
            return;
        }
    }
    cout << "ERROR: An invalid ID to update\n";
}

static void op_delete(Employee* &arr, int &size, int id) {
    if (size <= 0) { cout << "ERROR: There is no Employee\n"; return; }
    int idx = -1;
    for (int i = 0; i < size; ++i) if (arr[i].get_id() == id) { idx = i; break; }
    if (idx == -1) { cout << "ERROR: An invalid ID to delete\n"; return; }
    int new_size = size - 1;
    Employee *new_arr = (new_size > 0) ? new Employee[new_size] : nullptr;
    int w = 0;
    for (int i = 0; i < size; ++i) if (i != idx) new_arr[w++] = arr[i];
    delete[] arr;
    arr = new_arr;
    size = new_size;
}

int main(int argc, char *argv[]) {
    if (argc != 3) { cout << "invalid argument count\n"; return 1; }
    string data_file = argv[1];
    string ops_file  = argv[2];

    fstream data_fptr(data_file.c_str(), ios::in);
    if (!data_fptr.is_open()) { cout << "data file cannot be opened\n"; return 1; }

    int size = 0, max_id = 0;
    Employee *employees = load_employees(data_fptr, size, max_id);
    data_fptr.close();

    fstream op_fptr(ops_file.c_str(), ios::in);
    if (!op_fptr.is_open()) { cout << "operation file cannot be opened\n"; delete[] employees; return 1; }

    string line;
    while (getline(op_fptr, line)) {
        if (line.empty()) continue;
        string op; int id, sal, dep;
        if (!parse_operation_line(line, op, id, sal, dep)) { cout << "invalid operation has been obtained from operations file: " << line << "\n"; continue; }

        // Optional: uncomment timing for per-operation benchmarking
        // clock_t start = clock();

        if (op == "ADD")       op_add(employees, size, max_id, sal, dep);
        else if (op == "UPDATE") op_update(employees, size, id, sal, dep);
        else if (op == "DELETE") op_delete(employees, size, id);
        else cout << "invalid operation has been obtained from operations file: " << op << "\n";

        // clock_t end = clock();
        // cout << op << ": array solution " << (double)(end - start) * 1000 / CLOCKS_PER_SEC << " milliseconds\n";
    }
    op_fptr.close();

    write_csv("array_solution.csv", employees, size);
    delete[] employees;
    return 0;
}

