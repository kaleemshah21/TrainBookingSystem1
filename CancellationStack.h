#pragma once
#ifndef CANCELLATION_STACK_H
#define CANCELLATION_STACK_H

//includes cancellationRecord so each stack node can store a cancelled booking
#include "CancellationRecord.h"

//[Stack Node]
//stackNode represents one item inside the cancellation history stack
class StackNode {
public:
    /*Stores the cancellation details.
    This includes the passenger and the cancelled seat number.*/
    CancellationRecord data;
    StackNode* next;

    //Constructor to create a new stack node

    StackNode(CancellationRecord record = CancellationRecord());
};

//[Stack]
/*CancellationStack stores the cancellation history for a train
it uses last in first out behaviour so the most recent cancellation is the first
one that can be undone*/
class CancellationStack {
private:
    //points to the top of the stack(most recent cancellation
    StackNode* topNode;

    //constructor uses to create an empty cancellation stack
public:
    CancellationStack();
    //checks whether the stack is empty
    bool empty();
    //adds a cancellation record to the top of the stack
    void push(CancellationRecord record);
    //removes the most recent cancellation record and returns it
    CancellationRecord pop();
    //displays the cancellation history from most recent to oldest
    void display();
    //destructor
    ~CancellationStack();
};

#endif