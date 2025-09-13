#include <iostream>
#include <fstream>
#include <string>

#include "Node.hpp"
#include <stack>

#include "MyStack.hpp"
#include "MyPseudoQueue.hpp"

using namespace std;


int main(int argc, char* argv[]) {

    ////// Step 1: Test the Stack //////
    // MyStack S;
    // S.print();
    // S.push(new Node(1, "A"));
    // S.push(new Node(2, "B"));
    // S.push(new Node(2, "F"));
    // S.print();
    // S.pop();
    // S.print();
    // S.push(new Node(3, "C"));
    // S.push(new Node(4, "D"));
    // S.print();
    // cout<<"is empty: " << S.empty() << endl;
    // S.pop();
    // S.pop();
    // S.pop();
    // S.pop();
    // S.print();

    ////// Step 2: Test the PseudoQueue //////
    // MyPseudoQueue Q;
    // Q.print();
    // Q.enqueue(new Node(1, "A"));
    // Q.enqueue(new Node(2, "B"));
    // Q.print();
    // Q.dequeue();
    // Q.print();
    // Q.enqueue(new Node(3, "C"));
    // Q.enqueue(new Node(4, "D"));
    // Q.print();
    // cout<<"is empty: " << Q.empty() << endl;
    // Q.dequeue();
    // Q.print();
    // Q.dequeue();
    // Q.print();
    // Q.dequeue();
    // Q.dequeue();

    ////// Step 3: Implement a single core processor simulation as described //////
    ifstream jobFile("job-list.txt");
    int incomingProcessTime, runningProcessTime;
    std::string incomingJobName, runningJobName;
    MyPseudoQueue PQ;

    if (!jobFile.is_open()){
        cout << "Error: cant open the file" << endl;
        return 0;
    }

    // Loop until the queue is empty and the file is finished reading
    while (!PQ.empty() || !jobFile.eof()){
        
        // Read until the end of the file
        if (!jobFile.eof()){
            jobFile >> incomingJobName >> incomingProcessTime;
            cout << "Incoming process: " << incomingJobName << incomingProcessTime << endl;

            // Read from the file to check if there is any jobs incoming
            if (incomingJobName != "pass"){
                PQ.enqueue(new Node(incomingProcessTime, incomingJobName));
            }
        }

        // dequeue the process from the queue and run it for 1 second and then enqueue it back to the queue if it is not finished
        Node* curr_p = PQ.front();
        
        // If the queue is empty, skip the rest of the loop 
        if (curr_p == nullptr)
            continue;

        // Before calling dequeue, backup its data
        runningJobName = curr_p->getName();
        runningProcessTime = curr_p->getValue();

        PQ.dequeue();
        
        // Process runs for 1 second
        runningProcessTime -= 1;
        
        // Enqueue it back to the queue if it is not finished yet
        if (runningProcessTime > 0)
        {
            PQ.enqueue(new Node(runningProcessTime, runningJobName));
        }
        else
        {
            cout << "Job " << runningJobName << " is completed" << endl;
        }
        
        cout << "Queue: ";
        PQ.print();
    }

    return 0;
}