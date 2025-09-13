// BLG 223E - Data Structures
// Homework 2 - STL List of Class Objects Solution
// ----------------------------------------------------------------------------------
// Loads employees into a std::list<Employee>, applies operations (ADD/UPDATE/DELETE),
// and writes "list_solution.csv".
//
// Build:  g++ -std=c++11 list_solution.cpp -o list_solution
// Run:    ./list_solution hw1.csv operations.txt

#include <ctime>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <list>

using namespace std;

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

static void write_csv(const char *filename, const list<Employee> &lst) {
    fstream out(filename, ios::out);
    if (!out.is_open()) { cout << "output file cannot be opened\n"; return; }
    out << "Employee_ID;Salary;Department\n";
    for (list<Employee>::const_iterator it = lst.begin(); it != lst.end(); ++it) {
        out << it->get_id() << ";" << it->get_salary() << ";" << it->get_department() << "\n";
    }
    out.close();
}

int main(int argc, char *argv[]) {
    if (argc != 3) { cout << "invalid argument count\n"; return 1; }
    string data_file = argv[1];
    string ops_file  = argv[2];

    fstream data_fptr(data_file.c_str(), ios::in);
    if (!data_fptr.is_open()) { cout << "data file cannot be opened\n"; return 1; }

    string line;
    if (!getline(data_fptr, line)) { /* header */ }
    list<Employee> employees;
    int max_id = 0;
    while (getline(data_fptr, line)) {
        int id, sal, dep;
        if (!parse_employee_row(line, id, sal, dep)) continue;
        if (id > max_id) max_id = id;
        employees.push_back(Employee(id, sal, dep));
    }
    data_fptr.close();

    fstream op_fptr(ops_file.c_str(), ios::in);
    if (!op_fptr.is_open()) { cout << "operation file cannot be opened\n"; return 1; }

    while (getline(op_fptr, line)) {
        if (line.empty()) continue;
        string op; int id, sal, dep;
        if (!parse_operation_line(line, op, id, sal, dep)) { cout << "invalid operation has been obtained from operations file: " << line << "\n"; continue; }

        // clock_t start = clock();

        if (op == "ADD") {
            int new_id = max_id + 1;
            employees.push_back(Employee(new_id, sal, dep));
            max_id = new_id;
        } else if (op == "UPDATE") {
            bool found = false;
            for (list<Employee>::iterator it = employees.begin(); it != employees.end(); ++it) {
                if (it->get_id() == id) {
                    it->set_salary(sal);
                    it->set_department(dep);
                    found = true; break;
                }
            }
            if (!found) cout << "ERROR: An invalid ID to update\n";
        } else if (op == "DELETE") {
            if (employees.empty()) { cout << "ERROR: There is no Employee\n"; continue; }
            bool found = false;
            for (list<Employee>::iterator it = employees.begin(); it != employees.end(); ++it) {
                if (it->get_id() == id) {
                    employees.erase(it);
                    found = true; break;
                }
            }
            if (!found) cout << "ERROR: An invalid ID to delete\n";
        } else {
            cout << "invalid operation has been obtained from operations file: " << op << "\n";
        }

        // clock_t end = clock();
        // cout << op << ": list solution " << (double)(end - start) * 1000 / CLOCKS_PER_SEC << " milliseconds\n";
    }
    op_fptr.close();

    write_csv("list_solution.csv", employees);
    return 0;
}

