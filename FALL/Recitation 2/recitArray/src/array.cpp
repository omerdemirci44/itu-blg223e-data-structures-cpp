#pragma once
#include <iostream>
#include <stdio.h>
#include <string>
#include "student.h"

using namespace std;


bool perform_operation(char);
void print_menu();
void listStudents();
void addStudent();


int capacity = 0;
Student array_students[10];

int main(){

    bool end = false;
    char choice;


    while (!end)
    {
        print_menu();
        cin >> choice;
        end = perform_operation(choice);
    }

    return EXIT_SUCCESS;
}

void print_menu()
{
    cout << "Choose an operation" << endl;
    cout << "A: Add student" << endl;
    cout << "L: List students"<< endl;
    cout << "E: Exit" << endl;
    cout << "Enter a choice {A,L,E}: ";
}

bool perform_operation(char choice)
{
    bool terminate = false;
    string strday;

    switch (choice)
    {
    case 'L':
    case 'l':
        listStudents();
        break;
    case 'A':
    case 'a':
        addStudent();
        break;
    case 'E':
    case 'e':
        terminate = true;
        break;
    default:
        cout << "Error: You have entered an invalid choice" << endl;
        cin >> choice;
        terminate = perform_operation(choice);
        break;
    }
    return terminate;
}

void listStudents()
{   //*** Fill here. List array_students array with student name and ids.
   
}

void addStudent()
{
    string first_name, last_name;
    int id;
    cout << "Enter the first name of student: ";
    cin >> first_name;
    cout << "Enter the last name of student: ";
    cin >> last_name;
    cout << "Enter the id of student: ";
    cin >> id;

    //*** Fill here. Set the name and ids of the student for array_students array
    //and increase capacity by 1.
    
    
}
