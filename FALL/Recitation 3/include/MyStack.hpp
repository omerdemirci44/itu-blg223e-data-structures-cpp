#ifndef MY_STACK_HPP
#define MY_STACK_HPP

#include "Node.hpp"

class MyStack
{
private:
    Node *head;
    int numNodes;
public:
    MyStack();
    ~MyStack();
    void push(Node *);
    void pop();
    Node* top();
    bool empty();
    int size();
    void print();
};

#endif // MY_STACK_HPP