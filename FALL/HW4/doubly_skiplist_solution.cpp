// BLG 223E - Data Structures
// Homework 4 - Doubly (2-pointer) Skip List Solution
// ----------------------------------------------------------------------------------
// Implements a Skip List over Employee IDs using only `next` and `below` pointers.
// - CSV delimiter: ';' with header "Employee_ID;Salary;Department"
// - Ops: "ADD;salary;department" | "UPDATE;id;salary;department" | "DELETE;id"
// - New IDs are max_id + 1; deleted IDs are NOT reused
// - Exact error messages (spec):
//     "ERROR: An invalid ID to update"
//     "ERROR: An invalid ID to delete"
//     "ERROR: There is no Employee"
// - Output file: "output.csv" (sorted by ID from bottom level)
//
// Height policy (per spec):
//   Default height = 5 (you can override with argv[3]).
//   Tower height for inserts is determined by coin toss p = 0.5 per level.
//   No STL containers are used.
//
// Build:  g++ -std=c++11 doubly_skiplist_solution.cpp -o skip2
// Run:    ./skip2 <data_csv> <operations_file> [height]
#include <iostream>
#include <fstream>
#include <string>
#include <climits>
#include <ctime>
using namespace std;

class Employee {
private:
    int id, salary, department;
public:
    Employee(): id(0), salary(0), department(0) {}
    Employee(int i, int s, int d): id(i), salary(s), department(d) {}
    int  get_id() const { return id; }
    int  get_salary() const { return salary; }
    int  get_department() const { return department; }
    void set_id(int i) { id = i; }
    void set_salary(int s) { salary = s; }
    void set_department(int d) { department = d; }
};

class DNode {
private:
    Employee* data;
    DNode* next;
    DNode* below;
public:
    DNode(Employee* e=nullptr): data(e), next(nullptr), below(nullptr) {}
    Employee* get_employee() const { return data; }
    DNode* get_next() const { return next; }
    DNode* get_below() const { return below; }
    void set_employee(Employee* e) { data = e; }
    void set_next(DNode* n) { next = n; }
    void set_below(DNode* b) { below = b; }
};

class DoublySkipList {
private:
    DNode* head;   // top-left sentinel (INT_MIN)
    int height;    // number of levels

    static bool parse_row(const string& line, int& id, int& sal, int& dep) {
        string a,b,c; int st=0;
        for (size_t i=0;i<line.size();++i){
            char ch=line[i];
            if (ch==';'){ if(st<2) st++; continue; }
            if (st==0) a+=ch; else if(st==1) b+=ch; else if(st==2) c+=ch;
        }
        if (a.empty()||b.empty()||c.empty()) return false;
        try{ id=stoi(a); sal=stoi(b); dep=stoi(c);}catch(...){return false;}
        return true;
    }
    static bool parse_op(const string& line, string& op, string& a, string& b, string& c){
        op=a=b=c="";
        int st=0; for(size_t i=0;i<line.size();++i){ char ch=line[i];
            if (ch==';'){ if(st<3) st++; continue; }
            if (st==0) op+=ch; else if(st==1) a+=ch; else if(st==2) b+=ch; else if(st==3) c+=ch;
        }
        return !op.empty();
    }
    static int coin_height(int max_h){ int lvl=1; while (lvl<max_h && (rand()&1)) ++lvl; return lvl; }

    void init_levels(int h){
        height = h;
        head = new DNode(new Employee(INT_MIN,0,0));
        DNode* t = head;
        for(int i=1;i<height;i++){
            DNode* down = new DNode(new Employee(INT_MIN,0,0));
            t->set_below(down);
            t = down;
        }
        DNode* prev_max = nullptr;
        t = head;
        for(int i=0;i<height;i++){
            DNode* end = new DNode(new Employee(INT_MAX,0,0));
            if (prev_max) prev_max->set_below(end);
            prev_max = end;
            t->set_next(end);
            t = t->get_below();
        }
    }
    DNode* bottom_head() const {
        DNode* t=head; while(t && t->get_below()) t=t->get_below(); return t;
    }
public:
    DoublySkipList(): head(nullptr), height(0) {}
    explicit DoublySkipList(int h): head(nullptr), height(0) { init_levels(h); }
    ~DoublySkipList(){ clear(); }

    void reset(int h){ clear(); init_levels(h); }

    void clear(){
        if(!head) return;
        // free Employee objects once from bottom row
        DNode* bot = bottom_head();
        for(DNode* p = bot->get_next(); p && p->get_employee()->get_id()!=INT_MAX; p = p->get_next()){
            delete p->get_employee();
            p->set_employee(nullptr);
        }
        // delete all nodes level by level (including sentinels & their dummy Employees)
        DNode* lvl = head;
        while(lvl){
            DNode* row = lvl;
            DNode* next_lvl = lvl->get_below();
            while(row){
                DNode* nx = row->get_next();
                delete row->get_employee();
                delete row;
                row = nx;
            }
            lvl = next_lvl;
        }
        head=nullptr; height=0;
    }

    void insert(Employee* e){
        int want = coin_height(height);
        DNode* cur = head;
        DNode* preds[1024]; int lvl = 0;
        while(cur){
            while(cur->get_next()->get_employee()->get_id() < e->get_id()) cur = cur->get_next();
            preds[lvl++] = cur;
            cur = cur->get_below();
        }
        DNode* below_created = nullptr;
        for(int i=0;i<lvl;i++){
            int level_from_bottom = lvl - i;
            if (level_from_bottom <= want){
                DNode* left = preds[i];
                DNode* right = left->get_next();
                DNode* node = new DNode(e);
                left->set_next(node);
                node->set_next(right);
                if (below_created) node->set_below(below_created);
                below_created = node;
            }
        }
    }

    void update(int id, int salary, int department){
        bool found=false;
        DNode* cur=head;
        while(cur){
            while(cur->get_next()->get_employee()->get_id() < id) cur=cur->get_next();
            if (cur->get_next()->get_employee()->get_id() == id){
                cur->get_next()->get_employee()->set_salary(salary);
                cur->get_next()->get_employee()->set_department(department);
                found=true;
                cur = cur->get_below();
            } else cur = cur->get_below();
        }
        if(!found) cout << "ERROR: An invalid ID to update\n";
    }

    void remove(int id){
        DNode* bot = bottom_head();
        if (bot->get_next()->get_employee()->get_id()==INT_MAX){
            cout << "ERROR: There is no Employee\n"; return;
        }
        bool found=false;
        DNode* cur=head;
        while(cur){
            while(cur->get_next()->get_employee()->get_id() < id) cur=cur->get_next();
            if (cur->get_next()->get_employee()->get_id() == id){
                DNode* victim = cur->get_next();
                cur->set_next(victim->get_next());
                if (!victim->get_below()) { delete victim->get_employee(); victim->set_employee(nullptr); }
                delete victim;
                found=true;
                cur = cur->get_below();
            } else cur = cur->get_below();
        }
        if(!found) cout << "ERROR: An invalid ID to delete\n";
    }

    Employee* search(int id) const {
        DNode* cur=head;
        while(cur){
            while(cur->get_next()->get_employee()->get_id() < id) cur=cur->get_next();
            if (cur->get_next()->get_employee()->get_id() == id) return cur->get_next()->get_employee();
            cur = cur->get_below();
        }
        return nullptr;
    }

    void dumpToFile(ofstream& out){
        out << "Employee_ID;Salary;Department\n";
        DNode* bot = bottom_head();
        DNode* p = bot->get_next();
        while(p && p->get_employee()->get_id()!=INT_MAX){
            Employee* e = p->get_employee();
            out << e->get_id() << ";" << e->get_salary() << ";" << e->get_department() << "\n";
            p = p->get_next();
        }
    }
};

int main(int argc, char* argv[]){
    srand((unsigned)time(NULL));
    if (argc!=3 && argc!=4){ cout << "invalid argument count\n"; return 1; }
    string data_file = argv[1], ops_file = argv[2];
    int height = 5;
    if (argc==4){ try{ height = stoi(argv[3]); }catch(...){ height=5; } if (height<2) height=2; if (height>1000) height=1000; }

    ifstream data_in(data_file.c_str(), ios::in);
    if (!data_in.is_open()){ cout << "data file cannot be opened\n"; return 1; }
    string line;
    if (!getline(data_in, line)){ /* header or empty */ }

    DoublySkipList sl(height);
    int max_id = 0;

    while (getline(data_in, line)){
        if(line.empty()) continue;
        int id,sal,dep;
        if (!DoublySkipList::parse_row(line,id,sal,dep)) continue;
        if (id>max_id) max_id = id;
        sl.insert(new Employee(id,sal,dep));
    }
    data_in.close();

    ifstream ops_in(ops_file.c_str(), ios::in);
    if (!ops_in.is_open()){ cout << "operation file cannot be opened\n"; return 1; }

    while (getline(ops_in, line)){
        if (line.empty()) continue;
        string op,a,b,c;
        if (!DoublySkipList::parse_op(line,op,a,b,c)){ cout << "invalid operation has been obtained from operations file: " << line << "\n"; continue; }
        if (op=="ADD"){
            int sal,dep; try{ sal=stoi(a); dep=stoi(b);}catch(...){ cout << "invalid operation has been obtained from operations file: " << line << "\n"; continue; }
            max_id += 1;
            sl.insert(new Employee(max_id,sal,dep));
        } else if (op=="UPDATE"){
            int id,sal,dep; try{ id=stoi(a); sal=stoi(b); dep=stoi(c);}catch(...){ cout << "invalid operation has been obtained from operations file: " << line << "\n"; continue; }
            sl.update(id,sal,dep);
        } else if (op=="DELETE"){
            int id; try{ id=stoi(a);}catch(...){ cout << "invalid operation has been obtained from operations file: " << line << "\n"; continue; }
            sl.remove(id);
        } else {
            cout << "invalid operation has been obtained from operations file: " << op << "\n";
        }
    }
    ops_in.close();

    ofstream out("output.csv", ios::out);
    if (!out.is_open()){ cout << "output file cannot be opened\n"; return 0; }
    sl.dumpToFile(out);
    out.close();
    return 0;
}
