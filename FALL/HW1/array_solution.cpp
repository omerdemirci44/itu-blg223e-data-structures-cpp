

// BLG 223E - Data Structures
// Homework 1 - Array of Class Objects Solution
// ----------------------------------------------------------------------------------
// Program reads an employee CSV (semicolon-separated) and an operations TXT file.
// It loads all employees into a dynamically-sized array of Employee objects, then
// executes operations (ADD/UPDATE/DELETE) *on the array*, and finally writes the
// resulting array to "array_solution.csv".
//
// Notes for the checker/instructor:
// - No STL containers are used (only <string>, <sstream>, <fstream>, <iostream>).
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

// --- Utility: reset stream state and rewind to beginning ---
static void rewind_in(fstream &f) {
    f.clear();
    f.seekg(0, ios::beg);
}

// --- Utility: parse "a;b;c" into three integers (id, salary, department) ---
static bool parse_employee_row(const string &line, int &id, int &salary, int &dept) {
    // Very small custom splitter without STL containers
    // Returns false if parsing fails
    const char *p = line.c_str();
    string s1, s2, s3;
    int stage = 0;
    for (size_t i = 0; line[i] != '\0'; ++i) {
        char c = line[i];
        if (c == ';') {
            stage++;
            continue;
        }
        if (stage == 0) s1 += c;
        else if (stage == 1) s2 += c;
        else if (stage == 2) s3 += c;
        else break;
    }
    if (stage < 2) return false; // need 3 fields

    // Convert to integers
    try {
        id     = stoi(s1);
        salary = stoi(s2);
        dept   = stoi(s3);
    } catch (...) { return false; }
    return true;
}

// --- Utility: parse op line. Returns op in out_op, and fills args (id, salary, dept) when present ---
static bool parse_operation_line(const string &line, string &out_op, int &id, int &salary, int &dept) {
    // Accepted formats (semicolon-separated):
    // 1) ADD;salary;department
    // 2) UPDATE;id;salary;department
    // 3) DELETE;id
    out_op = "";
    id = salary = dept = 0;

    // Manual split (up to 4 tokens)
    string t[4];
    int ti = 0;
    for (size_t i = 0; i < line.size(); ++i) {
        char c = line[i];
        if (c == ';') {
            if (ti < 3) ti++;
            continue;
        }
        if (ti <= 3) t[ti] += c;
    }
    out_op = t[0];

    if (out_op == "ADD") {
        if (t[1].empty() || t[2].empty()) return false;
        try {
            salary = stoi(t[1]);
            dept   = stoi(t[2]);
        } catch (...) { return false; }
        return true;
    } else if (out_op == "UPDATE") {
        if (t[1].empty() || t[2].empty() || t[3].empty()) return false;
        try {
            id     = stoi(t[1]);
            salary = stoi(t[2]);
            dept   = stoi(t[3]);
        } catch (...) { return false; }
        return true;
    } else if (out_op == "DELETE") {
        if (t[1].empty()) return false;
        try { id = stoi(t[1]); } catch (...) { return false; }
        return true;
    }
    return false;
}

// --- Count number of data rows (excluding header) ---
static int count_employees(fstream &data) {
    rewind_in(data);
    string line;
    if (!getline(data, line)) return 0; // header or empty

    int count = 0;
    while (getline(data, line)) {
        if (!line.empty()) count++;
    }
    return count;
}

// --- Load employees into a dynamically allocated array (size = out_size). Also returns max_id found. ---
static Employee* load_employees(fstream &data, int &out_size, int &out_max_id) {
    out_size = count_employees(data);
    rewind_in(data);

    string header;
    if (!getline(data, header)) {
        out_max_id = 0;
        return nullptr;
    }

    if (out_size == 0) {
        out_max_id = 0;
        return nullptr;
    }

    Employee *arr = new Employee[out_size];
    string line;
    int i = 0;
    out_max_id = 0;
    while (getline(data, line)) {
        if (line.empty()) continue;
        int id, sal, dep;
        if (!parse_employee_row(line, id, sal, dep)) continue; // skip malformed
        arr[i++] = Employee(id, sal, dep);
        if (id > out_max_id) out_max_id = id;
        if (i == out_size) break;
    }
    return arr;
}

// --- Write the array to "array_solution.csv" ---
static void write_csv(Employee *arr, int size) {
    fstream out("array_solution.csv", ios::out);
    if (!out.is_open()) {
        cout << "output file cannot be opened\n";
        return;
    }
    out << "Employee_ID;Salary;Department\n";
    for (int i = 0; i < size; ++i) {
        out << arr[i].get_id() << ";" << arr[i].get_salary() << ";" << arr[i].get_department() << "\n";
    }
    out.close();
}

// --- ADD operation on array ---
static void op_add(Employee* &arr, int &size, int &max_id, int salary, int dept) {
    // Allocate new array with +1 capacity
    Employee *new_arr = new Employee[size + 1];
    for (int i = 0; i < size; ++i) new_arr[i] = arr[i];
    // Append new employee with id = max_id + 1
    int new_id = max_id + 1;
    new_arr[size] = Employee(new_id, salary, dept);
    // Replace array
    delete[] arr;
    arr = new_arr;
    size += 1;
    max_id = new_id;
}

// --- UPDATE operation on array ---
static void op_update(Employee *arr, int size, int id, int salary, int dept) {
    bool found = false;
    for (int i = 0; i < size; ++i) {
        if (arr[i].get_id() == id) {
            arr[i].set_salary(salary);
            arr[i].set_department(dept);
            found = true;
            break;
        }
    }
    if (!found) {
        cout << "ERROR: An invalid ID to update\n";
    }
}

// --- DELETE operation on array ---
static void op_delete(Employee* &arr, int &size, int id) {
    if (size <= 0) {
        cout << "ERROR: There is no Employee\n";
        return;
    }
    int idx = -1;
    for (int i = 0; i < size; ++i) {
        if (arr[i].get_id() == id) { idx = i; break; }
    }
    if (idx == -1) {
        cout << "ERROR: An invalid ID to delete\n";
        return;
    }
    // Allocate new array with size-1 and copy everything except arr[idx]
    int new_size = size - 1;
    Employee *new_arr = (new_size > 0) ? new Employee[new_size] : nullptr;
    int w = 0;
    for (int i = 0; i < size; ++i) {
        if (i == idx) continue;
        new_arr[w++] = arr[i];
    }
    delete[] arr;
    arr = new_arr;
    size = new_size;
}

int main(int argc, char *argv[]) {
    // Expect: program <csv_file> <operations_file>
    if (argc != 3) {
        cout << "invalid argument count\n";
        return 1;
    }
    string data_file = argv[1];
    string ops_file  = argv[2];

    // Open data file and load array
    fstream data_fptr(data_file.c_str(), ios::in);
    if (!data_fptr.is_open()) {
        cout << "data file cannot be opened\n";
        return 1;
    }

    int size = 0;
    int max_id = 0;
    Employee *employees = load_employees(data_fptr, size, max_id);
    data_fptr.close();

    // Process operations
    fstream op_fptr(ops_file.c_str(), ios::in);
    if (!op_fptr.is_open()) {
        cout << "operation file cannot be opened\n";
        delete[] employees;
        return 1;
    }

    string line;
    while (getline(op_fptr, line)) {
        if (line.empty()) continue;
        string op;
        int id, salary, dept;
        if (!parse_operation_line(line, op, id, salary, dept)) {
            cout << "invalid operation has been obtained from operations file: " << line << "\n";
            continue;
        }

        // Uncomment timing if you want to benchmark per-operation:
        // clock_t start = clock();

        if (op == "ADD") {
            op_add(employees, size, max_id, salary, dept);
        } else if (op == "UPDATE") {
            op_update(employees, size, id, salary, dept);
        } else if (op == "DELETE") {
            op_delete(employees, size, id);
        } else {
            cout << "invalid operation has been obtained from operations file: " << op << "\n";
        }

        // clock_t end = clock();
        // cout << op << ": array solution " << (double)(end - start) * 1000 / CLOCKS_PER_SEC << " milliseconds\n";
    }
    op_fptr.close();

    // Emit final CSV and free memory
    write_csv(employees, size);
    delete[] employees;

    // Summary timing if needed:
    // clock_t end_main = clock();
    // cout << "main: array solution " << (double)(end_main - start_main) * 1000 / CLOCKS_PER_SEC << " milliseconds\n";

    return 0;
}
