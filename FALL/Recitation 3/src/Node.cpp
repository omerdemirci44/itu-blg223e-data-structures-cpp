#include "Node.hpp"
#include <iostream>
#include <string>

using namespace std;

Node::Node(int value, string name)
{
    this->value = value;
    this->name = name;
}

int Node::getValue()
{
    return this->value;
}

void Node::setValue(int value)
{
    this->value = value;
}

string Node::getName()
{
    return this->name;
}

void Node::setName(string name)
{
    this->name = name;
}

void Node::print()
{
    cout << name << "(" << value << ")";
}
