#ifndef NODE_HPP
#define NODE_HPP

#include <iostream>
#include <string>

class Node
{
private:
    int value;
    std::string name;

public:
    Node *next = nullptr;
    Node(int, std::string);
    int getValue();
    void setValue(int);
    std::string getName();
    void setName(std::string);
    void print();
};

#endif // NODE_HPP