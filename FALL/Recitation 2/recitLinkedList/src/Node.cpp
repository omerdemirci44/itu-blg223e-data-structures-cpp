#include <stdio.h>
#include "Node.h"

Node::Node(int id, string first_name, string last_name){
    this->id = id;
    this->first_name = first_name;
    this->last_name = last_name;
    this->next = NULL;
}

Node::~Node(){
}

void Node::set_id(int id){
    this->id=id;
}

int Node::get_id(){
    return this->id;
}

string Node::get_first_name(){
    return first_name;
}

void Node::set_first_name(string first_name){
    this->first_name = first_name;
}

string Node::get_last_name(){
    return last_name;
}
        
void Node::set_last_name(string last_name){
    this->last_name = last_name;
}

void Node::set_next(Node* next){
    this->next=next;
}

Node* Node::get_next(){
    return this->next;
}