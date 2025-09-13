#include <iostream>
using namespace std;

/*
Enter code for class Student here.
Read statement for specification.
*/


int main() {
    int id;
    string first_name, last_name;
    
    cout << "Enter student info in the form of [id] [name] [surname]\n";
    cin >> id >> first_name >> last_name;
    
    Student st;
    st.set_id(id);
    st.set_first_name(first_name);
    st.set_last_name(last_name);
    
    cout << "\nDisplaying the student information:\n";
    cout << st.get_id() << "\n";
    cout << st.get_last_name() << ", " << st.get_first_name() << "\n";
    cout << "\n";
   
    
    return 0;
}