// BLG 223E - Data Structures
// Homework 4 - Quadruply (4-pointer) Skip List Solution
// ----------------------------------------------------------------------------------
// Implements a Skip List with `next`, `prev`, `below`, `above` pointers.
// - CSV delimiter: ';' with header "Employee_ID;Salary;Department"
// - Ops: "ADD;salary;department" | "UPDATE;id;salary;department" | "DELETE;id"
// - New IDs are max_id + 1; deleted IDs are NOT reused
// - Exact error messages (spec):
//     "ERROR: An invalid ID to update"
//     "ERROR: An invalid ID to delete"
//     "ERROR: There is no Employee"
// - Output file: "output.csv" (sorted by ID from bottom level)
//
// Height policy: default height = 5; optional argv[3] overrides (clamped to [2,1000]);
// insert tower height via coin toss p=0.5 per level.
//
// Build:  g++ -std=c++11 quadruply_skiplist_solution.cpp -o skip4
// Run:    ./skip4 <data_csv> <operations_file> [height]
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

class QNode {
private:
    Employee* data;
    QNode* next;
    QNode* prev;
    QNode* below;
    QNode* above;
public:
    QNode(Employee* e=nullptr): data(e), next(nullptr), prev(nullptr), below(nullptr), above(nullptr) {}
    Employee* get_employee() const { return data; }
    QNode* get_next() const { return next; }
    QNode* get_prev() const { return prev; }
    QNode* get_below() const { return below; }
    QNode* get_above() const { return above; }
    void set_employee(Employee* e){ data=e; }
    void set_next(QNode* n){ next=n; }
    void set_prev(QNode* p){ prev=p; }
    void set_below(QNode* b){ below=b; }
    void set_above(QNode* a){ above=a; }
};

class QuadruplySkipList {
private:
    QNode* head; // top-left INT_MIN sentinel
    int height;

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
    static int coin_height(int max_h){ int lvl=1; while(lvl<max_h && (rand()&1)) ++lvl; return lvl; }

    void init_levels(int h){
        height=h;
        head = new QNode(new Employee(INT_MIN,0,0));
        QNode* t=head;
        for(int i=1;i<h;i++){
            QNode* down = new QNode(new Employee(INT_MIN,0,0));
            t->set_below(down);
            down->set_above(t);
            t=down;
        }
        QNode* prev_max=nullptr;
        t=head;
        for(int i=0;i<h;i++){
            QNode* end = new QNode(new Employee(INT_MAX,0,0));
            if (prev_max){ prev_max->set_below(end); end->set_above(prev_max); }
            prev_max=end;
            t->set_next(end); end->set_prev(t);
            t=t->get_below();
        }
    }
    QNode* bottom_head() const { QNode* t=head; while(t && t->get_below()) t=t->get_below(); return t; }

public:
    QuadruplySkipList(): head(nullptr), height(0) {}
    explicit QuadruplySkipList(int h): head(nullptr), height(0) { init_levels(h); }
    ~QuadruplySkipList(){ clear(); }
    void reset(int h){ clear(); init_levels(h); }

    void clear(){
        if(!head) return;
        // delete Employee objects once from bottom row
        QNode* bot = bottom_head();
        for(QNode* p = bot->get_next(); p && p->get_employee()->get_id()!=INT_MAX; p = p->get_next()){
            delete p->get_employee(); p->set_employee(nullptr);
        }
        // delete nodes across all levels (including sentinels + their dummy Employees)
        QNode* lvl=head;
        while(lvl){
            QNode* row=lvl; QNode* next_lvl=lvl->get_below();
            while(row){
                QNode* nx=row->get_next();
                delete row->get_employee();
                delete row;
                row=nx;
            }
            lvl=next_lvl;
        }
        head=nullptr; height=0;
    }

    void insert(Employee* e){
        int want = coin_height(height);
        QNode* preds[1024]; int lvl=0;
        QNode* cur=head;
        while(cur){
            while(cur->get_next()->get_employee()->get_id() < e->get_id()) cur=cur->get_next();
            preds[lvl++]=cur;
            cur=cur->get_below();
        }
        QNode* below_created=nullptr;
        for(int i=0;i<lvl;i++){
            int level_from_bottom = lvl - i;
            if (level_from_bottom <= want){
                QNode* left = preds[i];
                QNode* right = left->get_next();
                QNode* node = new QNode(e);
                left->set_next(node); node->set_prev(left);
                node->set_next(right); right->set_prev(node);
                if (below_created){ node->set_below(below_created); below_created->set_above(node); }
                below_created = node;
            }
        }
    }

    void update(int id, int salary, int department){
        bool found=false;
        QNode* cur=head;
        while(cur){
            while(cur->get_next()->get_employee()->get_id() < id) cur=cur->get_next();
            if (cur->get_next()->get_employee()->get_id() == id){
                cur->get_next()->get_employee()->set_salary(salary);
                cur->get_next()->get_employee()->set_department(department);
                found=true;
                cur=cur->get_below();
            } else cur=cur->get_below();
        }
        if(!found) cout << "ERROR: An invalid ID to update\n";
    }

    void remove(int id){
        QNode* bot = bottom_head();
        if (bot->get_next()->get_employee()->get_id()==INT_MAX){ cout << "ERROR: There is no Employee\n"; return; }
        bool found=false;
        QNode* cur=head;
        while(cur){
            while(cur->get_next()->get_employee()->get_id() < id) cur=cur->get_next();
            if (cur->get_next()->get_employee()->get_id() == id){
                QNode* victim = cur->get_next();
                QNode* R = victim->get_next();
                cur->set_next(R); R->set_prev(cur);
                if (!victim->get_below()){ delete victim->get_employee(); victim->set_employee(nullptr); }
                delete victim;
                found=true;
                cur=cur->get_below();
            } else cur=cur->get_below();
        }
        if(!found) cout << "ERROR: An invalid ID to delete\n";
    }

    Employee* search(int id) const {
        QNode* cur=head;
        while(cur){
            while(cur->get_next()->get_employee()->get_id() < id) cur=cur->get_next();
            if (cur->get_next()->get_employee()->get_id() == id) return cur->get_next()->get_employee();
            cur=cur->get_below();
        }
        return nullptr;
    }

    void dumpToFile(ofstream& out){
        out << "Employee_ID;Salary;Department\n";
        QNode* bot = bottom_head();
        QNode* p = bot->get_next();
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

    QuadruplySkipList sl(height);
    int max_id = 0;
    while (getline(data_in, line)){
        if(line.empty()) continue;
        int id,sal,dep;
        if (!QuadruplySkipList::parse_row(line,id,sal,dep)) continue;
        if (id>max_id) max_id=id;
        sl.insert(new Employee(id,sal,dep));
    }
    data_in.close();

    ifstream ops_in(ops_file.c_str(), ios::in);
    if (!ops_in.is_open()){ cout << "operation file cannot be opened\n"; return 1; }

    while (getline(ops_in, line)){
        if (line.empty()) continue;
        string op,a,b,c;
        if (!QuadruplySkipList::parse_op(line,op,a,b,c)){ cout << "invalid operation has been obtained from operations file: " << line << "\n"; continue; }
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
