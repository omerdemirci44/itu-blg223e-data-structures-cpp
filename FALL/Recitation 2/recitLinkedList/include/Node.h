#pragma once
#include <iostream>

using namespace std;

class Node{
    private:
        int id;
        string first_name;
        string last_name;
        Node* next;
    public:
        Node(int id,string fn ,string ln);
        ~Node();
        int get_id();
        void set_id(int id);
        string get_first_name();
        void set_first_name(string first_name);
        string get_last_name();
        void set_last_name(string last_name);
        void set_next(Node*);
        Node* get_next();

};

