#include <iostream>
#include <stdio.h>
#include <string>
#include "LinkedList.h"


using namespace std;



int main(){
    LinkedList* students=new LinkedList();

    //add students
    students->add_node(5,"john","smith");
    students->add_node(1, "adam", "brown");
    students->add_node(10, "blair", "benson");
    students->add_node(8, "pamela", "cruize");

    students->print_list();
    if(students->contains(10))
        cout<<"s contains 10"<<endl;
    students->remove_node(5);
    students->remove_node(1);
    if(!students->contains(1))
        cout<<"s does not contain 1"<<endl;
    students->remove_node(10);
    students->remove_node(8);

    students->print_list();

    delete students;
    return 0;
}