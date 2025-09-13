#pragma once
#include "Node.h"
using namespace std;

class LinkedList{
    private:
        Node* head;
    public:
        LinkedList();
        ~LinkedList();
        void add_node(int,string,string);
        void remove_node(int);
        void print_list();
        bool contains(int);

};


