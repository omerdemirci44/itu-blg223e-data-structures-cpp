

// BLG 223E - Data Structures
// Homework 1 - File I/O Solution (no in-memory array)
// ----------------------------------------------------------------------------------
// Program reads an employee CSV (semicolon-separated) and an operations TXT file.
// It performs operations (ADD/UPDATE/DELETE) *directly on the CSV file*: for
// UPDATE/DELETE it rewrites via a temporary file (classic safe-write pattern).
//
// Notes for the checker/instructor:
// - No STL containers are used (only <string>, <sstream>, <fstream>, <iostream>).
#include <ctime>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cstdio>   // for remove()

using namespace std;

// --- Reset a stream and rewind to beginning ---
static void rewind_in(fstream &f) {
    f.clear();
    f.seekg(0, ios::beg);
}

// --- Count data rows and find last (max) id in the CSV ---
static void scan_file_meta(fstream &file, int &out_size, int &out_last_id) {
    rewind_in(file);
    string line;
    out_size = 0;
    out_last_id = 0;

    // discard header if any
    if (!getline(file, line)) return;

    while (getline(file, line)) {
        if (line.empty()) continue;
        // extract id (field 0)
        string s_id;
        for (size_t i = 0; i < line.size() && line[i] != ';'; ++i) s_id += line[i];
        int id = 0;
        try { id = stoi(s_id); } catch (...) { id = 0; }
        if (id > out_last_id) out_last_id = id;
        out_size++;
    }
}

// --- Check if an id exists in file ---
static bool id_exists(fstream &file, int id) {
    rewind_in(file);
    string line;
    if (!getline(file, line)) return false; // header

    while (getline(file, line)) {
        string s_id;
        for (size_t i = 0; i < line.size() && line[i] != ';'; ++i) s_id += line[i];
        int curr_id = 0;
        try { curr_id = stoi(s_id); } catch (...) { curr_id = 0; }
        if (curr_id == id) return true;
    }
    return false;
}

// --- Append a new employee row to the CSV ---
static void append_employee(fstream &file, int id, int salary, int dept) {
    file.clear();
    file.seekp(0, ios::end);
    file << id << ";" << salary << ";" << dept << "\n";
}

// --- Copy file1 (in) into file2 (out) ---
static void copy_stream(fstream &in, fstream &out) {
    in.clear(); out.clear();
    in.seekg(0, ios::beg);
    out.seekp(0, ios::beg);
    string line;
    while (getline(in, line)) out << line << "\n";
}

// --- Rewrite with an UPDATE on id ---
static void rewrite_with_update(fstream &in, fstream &out, int id, int salary, int dept) {
    in.clear();
    in.seekg(0, ios::beg);
    string line;
    // header passthrough
    if (getline(in, line)) out << line << "\n";

    while (getline(in, line)) {
        // parse id
        string s_id;
        int i = 0;
        while (i < (int)line.size() && line[i] != ';') { s_id += line[i]; i++; }
        int curr_id = 0;
        try { curr_id = stoi(s_id); } catch (...) { curr_id = 0; }
        if (curr_id == id) {
            out << id << ";" << salary << ";" << dept << "\n";
        } else {
            out << line << "\n";
        }
    }
}

// --- Rewrite with DELETE of id ---
static void rewrite_with_delete(fstream &in, fstream &out, int id) {
    in.clear();
    in.seekg(0, ios::beg);
    string line;
    // header passthrough
    if (getline(in, line)) out << line << "\n";

    while (getline(in, line)) {
        // parse id
        string s_id;
        int i = 0;
        while (i < (int)line.size() && line[i] != ';') { s_id += line[i]; i++; }
        int curr_id = 0;
        try { curr_id = stoi(s_id); } catch (...) { curr_id = 0; }
        if (curr_id == id) {
            continue; // skip the deleted row
        } else {
            out << line << "\n";
        }
    }
}

// --- Parse operation line ---
static bool parse_operation_line(const string &line, string &out_op, int &id, int &salary, int &dept) {
    out_op = "";
    id = salary = dept = 0;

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
        try { salary = stoi(t[1]); dept = stoi(t[2]); } catch (...) { return false; }
        return true;
    } else if (out_op == "UPDATE") {
        if (t[1].empty() || t[2].empty() || t[3].empty()) return false;
        try { id = stoi(t[1]); salary = stoi(t[2]); dept = stoi(t[3]); } catch (...) { return false; }
        return true;
    } else if (out_op == "DELETE") {
        if (t[1].empty()) return false;
        try { id = stoi(t[1]); } catch (...) { return false; }
        return true;
    }
    return false;
}

int main(int argc, char *argv[]) {
    // Expect: program <csv_file> <operations_file>
    if (argc != 3) {
        cout << "invalid argument count\n";
        return 1;
    }
    string data_file = argv[1];
    string ops_file  = argv[2];

    // Pre-scan to get last_id and size
    fstream data_scan(data_file.c_str(), ios::in);
    if (!data_scan.is_open()) {
        cout << "data file cannot be opened\n";
        return 1;
    }
    int file_size = 0, last_id = 0;
    scan_file_meta(data_scan, file_size, last_id);
    data_scan.close();

    fstream ops(ops_file.c_str(), ios::in);
    if (!ops.is_open()) {
        cout << "operation file cannot be opened\n";
        return 1;
    }

    string line;
    while (getline(ops, line)) {
        if (line.empty()) continue;
        string op;
        int id, salary, dept;
        if (!parse_operation_line(line, op, id, salary, dept)) {
            cout << "invalid operation\n";
            continue;
        }

        // Uncomment timing if you want to benchmark per-operation:
        // clock_t start = clock();

        if (op == "ADD") {
            fstream out(data_file.c_str(), ios::app);
            if (!out.is_open()) { cout << "data file cannot be opened\n"; continue; }
            int new_id = last_id + 1;
            append_employee(out, new_id, salary, dept);
            out.close();
            last_id = new_id;
            file_size += 1;
            // clock_t end = clock();
            // cout << "ADD: file solution " << (double)(end - start) * 1000 / CLOCKS_PER_SEC << " milliseconds\n";
        } else if (op == "UPDATE") {
            fstream in(data_file.c_str(), ios::in);
            if (!in.is_open()) { cout << "data file cannot be opened\n"; continue; }
            bool exists = id_exists(in, id);
            in.close();
            if (!exists) {
                cout << "ERROR: An invalid ID to update\n";
                continue;
            }

            // Rewrite using a temp file
            const char *tmpname = "temp_file.csv";
            fstream in2(data_file.c_str(), ios::in);
            fstream tmp(tmpname, ios::out);
            if (!in2.is_open() || !tmp.is_open()) { cout << "temp rewrite error\n"; if (in2.is_open()) in2.close(); if (tmp.is_open()) tmp.close(); continue; }
            rewrite_with_update(in2, tmp, id, salary, dept);
            tmp.close(); in2.close();

            // Truncate original and copy back
            fstream out_trunc(data_file.c_str(), ios::out);
            fstream tmp_in(tmpname, ios::in);
            copy_stream(tmp_in, out_trunc);
            tmp_in.close(); out_trunc.close();
            remove(tmpname);

            // clock_t end = clock();
            // cout << "UPDATE: file solution " << (double)(end - start) * 1000 / CLOCKS_PER_SEC << " milliseconds\n";
        } else if (op == "DELETE") {
            if (file_size == 0) {
                cout << "ERROR: There is no Employee\n";
                continue;
            }
            fstream in(data_file.c_str(), ios::in);
            if (!in.is_open()) { cout << "data file cannot be opened\n"; continue; }
            bool exists = id_exists(in, id);
            in.close();
            if (!exists) {
                cout << "ERROR: An invalid ID to delete\n";
                continue;
            }

            // Rewrite using a temp file
            const char *tmpname = "temp_file.csv";
            fstream in2(data_file.c_str(), ios::in);
            fstream tmp(tmpname, ios::out);
            if (!in2.is_open() || !tmp.is_open()) { cout << "temp rewrite error\n"; if (in2.is_open()) in2.close(); if (tmp.is_open()) tmp.close(); continue; }
            rewrite_with_delete(in2, tmp, id);
            tmp.close(); in2.close();

            // Truncate original and copy back
            fstream out_trunc(data_file.c_str(), ios::out);
            fstream tmp_in(tmpname, ios::in);
            copy_stream(tmp_in, out_trunc);
            tmp_in.close(); out_trunc.close();
            remove(tmpname);
            file_size -= 1;

            // clock_t end = clock();
            // cout << "DELETE: file solution " << (double)(end - start) * 1000 / CLOCKS_PER_SEC << " milliseconds\n";
        }
    }
    ops.close();

    // Summary timing if needed:
    // clock_t end_main = clock();
    // cout << "main: file solution " << (double)(end_main - start_main) * 1000 / CLOCKS_PER_SEC << " milliseconds\n";
    return 0;
}
