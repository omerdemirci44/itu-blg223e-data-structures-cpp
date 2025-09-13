// Simple line-by-line file comparator for HW4 outputs
// Usage: g++ -std=c++11 file_checker_solution.cpp -o fchk
//        ./fchk <file1> <file2>
#include <iostream>
#include <fstream>
#include <string>
using namespace std;
int main(int argc, char* argv[]){
    if (argc!=3){ cout<<"invalid argument count\n"; return 1; }
    string a=argv[1], b=argv[2];
    ifstream f1(a.c_str()), f2(b.c_str());
    if (!f1.is_open()){ cout<<"fptr1 cannot be opened\n"; return 1; }
    if (!f2.is_open()){ cout<<"fptr2 cannot be opened\n"; return 1; }
    string l1, l2; size_t ln=1; bool same=true;
    while (true){
        bool g1 = static_cast<bool>(getline(f1,l1));
        bool g2 = static_cast<bool>(getline(f2,l2));
        if (!g1 && !g2) break;
        if (g1!=g2 || l1!=l2){
            same=false;
            cout<<"lines "<<ln<<" are not equal \n";
            cout<<"line1 : "<<(g1?l1:string("<EOF>"))<<"\n";
            cout<<"line2 : "<<(g2?l2:string("<EOF>"))<<"\n";
            break;
        }
        ++ln;
    }
    if (same) cout<<"files are equal\n";
    return 0;
}
