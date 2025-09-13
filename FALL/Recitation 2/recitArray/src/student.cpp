#include "student.h"

Student::Student(){
};

Student::~Student(){
};

int Student::get_id(){
    return id; 
}
    
void Student::set_id(int id){
    this->id = id;
}

string Student::get_first_name(){
    return first_name;
}

void Student::set_first_name(string first_name){
    this->first_name = first_name;
}

string Student::get_last_name(){
    return last_name;
}

void Student::set_last_name(string last_name){
    this->last_name = last_name;
}