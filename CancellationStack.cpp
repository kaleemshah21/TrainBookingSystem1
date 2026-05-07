#include <iostream>
#include "CancellationStack.h"
#include "TrainException.h"

using namespace std;


// Constructor for StackNode, each StackNode stores one cancellationRecord and 
//a pointer to the next node in the stack
StackNode::StackNode(CancellationRecord record) {
    //stores the cancellation record in the stack node and sets next to nullptr
    data = record;
    next = nullptr;
}
/*[Stack]
Constructor for CancellationStack, it starts empty so TopNode is set to nullptr*/
CancellationStack::CancellationStack() {
    topNode = nullptr;
}
//checks if the cancellation stack is empty, will return true if no cancellation records
//and false if the stack has at least 1 record
bool CancellationStack::empty() {
    return topNode == nullptr;
}

//Push
//pushes a new cancellation record to the top of the stack
//this is O(1) Complexity because the node is added to the top directly
void CancellationStack::push(CancellationRecord record) {
    StackNode* newNode = new StackNode(record);
    newNode->next = topNode;
    topNode = newNode;
}

//Pop
//This is last in first out behavior so the most recently pushed cancellation is
//removed first
//throws an TrainException if there is no cancellation history to pop
CancellationRecord CancellationStack::pop() {
    if (empty()) {
        throw TrainException("No cancellation history available.");
    }

    //temporarily stores the current top node so that it can be deleted
    //then saves the cancellation record before deleting the node
    //then moves the topnode to the next node in the stack and frees up
    //memory used by the old top node, then remturns the record
    StackNode* temp = topNode;
    CancellationRecord record = temp->data;

    topNode = topNode->next;
    delete temp;

    return record;
}

/*Displays all the cancellation records in the stack
starting from TopNode so the most recent cancellation is shown first*/

void CancellationStack::display() {
    //shows a message if stack is empty
    if (empty()) {
        cout << "No cancellation history.\n";
        return;
    }

    StackNode* temp = topNode;
    //loops through each of the nodes until the end of the stack is reached

    while (temp != nullptr) {
        cout << "Passenger ID: " << temp->data.passenger.id
            << ", Name: " << temp->data.passenger.name
            << ", Cancelled Seat: " << temp->data.seatNumber << "\n";

        temp = temp->next;
    }
}

//Destructor for CancellationStack
//deletes all StackNode objects to help prevent memory leaks

CancellationStack::~CancellationStack() {
    while (topNode != nullptr) {
        StackNode* temp = topNode;
        topNode = topNode->next;
        delete temp;
    }
}