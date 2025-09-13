#ifndef MY_PSEUDO_QUEUE_HPP
#define MY_PSEUDO_QUEUE_HPP

#include "Node.hpp"
#include "MyStack.hpp"

class MyPseudoQueue
{
private:
    MyStack stack1;
    MyStack stack2;

    // To encapsulate the reoccurring codes
    void _dumpStack1ToStack2(); 
    void _dumpStack2ToStack1();

public:
    MyPseudoQueue();
    ~MyPseudoQueue();
    void enqueue(Node *);
    void dequeue();
    Node* front();
    bool empty();
    int size();
    void print();
};

#endif // MY_PSEUDO_QUEUE_HPP