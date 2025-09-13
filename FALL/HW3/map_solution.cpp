// BLG 223E - Data Structures
// Homework 3 - std::map Solution
// ----------------------------------------------------------------------------------
// Uses std::map<int, Employee> to maintain employees sorted by ID.
// Implements ADD / UPDATE / DELETE with exact error texts required by spec.
// Writes final "output.csv" sorted by ascending Employee_ID.
//
// Build:  g++ -std=c++11 map_solution.cpp -o map_solution
// Run:    ./map_solution <data_csv> <operations_file>
//
// Notes:
// - New IDs are always max_id + 1 (never reuse deleted IDs).
// - Error messages:
//     * "ERROR: An invalid ID to update"
//     * "ERROR: An invalid ID to delete"
//     * "ERROR: There is no Employee"

#include <iostream>
#include <fstream>
#include <string>
#include <map>

using namespace std;

struct Employee {
    int id;
    int salary;
    int department;
};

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

int main(int argc, char* argv[]) {
    if (argc != 3) { cout << "invalid argument count\n"; return 1; }
    string data_file = argv[1], ops_file = argv[2];

    ifstream data_in(data_file.c_str(), ios::in);
    if (!data_in.is_open()) { cout << "data file cannot be opened\n"; return 1; }

    map<int, Employee> mp;
    string line;
    if (!getline(data_in, line)) { /* header */ }
    int max_id = 0;
    while (getline(data_in, line)) {
        if (line.empty()) continue;
        int id, sal, dep;
        if (!parse_employee_row(line, id, sal, dep)) continue;
        if (id > max_id) max_id = id;
        mp[id] = {id, sal, dep};
    }
    data_in.close();

    ifstream ops_in(ops_file.c_str(), ios::in);
    if (!ops_in.is_open()) { cout << "operation file cannot be opened\n"; return 1; }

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
            mp[max_id] = {max_id, sal, dep};
        }
        else if (t0 == "UPDATE") {
            if (t1.empty() || t2.empty() || t3.empty()) { cout << "invalid operation has been obtained from operations file: " << line << "\n"; continue; }
            int id, sal, dep; try { id = stoi(t1); sal = stoi(t2); dep = stoi(t3); } catch (...) { cout << "invalid operation has been obtained from operations file: " << line << "\n"; continue; }
            auto it = mp.find(id);
            if (it == mp.end()) { cout << "ERROR: An invalid ID to update\n"; continue; }
            it->second.salary = sal;
            it->second.department = dep;
        }
        else if (t0 == "DELETE") {
            if (t1.empty()) { cout << "invalid operation has been obtained from operations file: " << line << "\n"; continue; }
            int id; try { id = stoi(t1); } catch (...) { cout << "invalid operation has been obtained from operations file: " << line << "\n"; continue; }
            if (mp.empty()) { cout << "ERROR: There is no Employee\n"; continue; }
            auto it = mp.find(id);
            if (it == mp.end()) { cout << "ERROR: An invalid ID to delete\n"; continue; }
            mp.erase(it);
        }
        else {
            cout << "invalid operation has been obtained from operations file: " << line << "\n";
        }
    }
    ops_in.close();

    ofstream out("output.csv", ios::out);
    if (!out.is_open()) { cout << "output file cannot be opened\n"; return 0; }
    out << "Employee_ID;Salary;Department\n";
    for (auto it = mp.begin(); it != mp.end(); ++it) {
        out << it->second.id << ";" << it->second.salary << ";" << it->second.department << "\n";
    }
    out.close();

    return 0;
}
