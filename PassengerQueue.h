#pragma once
#ifndef PASSENGER_QUEUE_H
#define PASSENGER_QUEUE_H

//Includes Passenger so that each queue node can store the passenger details
#include "Passenger.h"

//[Queue Node] QueueNode represents one passenger inside the waiting list queue
class QueueNode {
public:
    //Stores the passenger waiting for a seat, so their ID, and name
    Passenger data;
    //Points to the next passenger in the queue, if its the last passenger in
    //the queue then next will be nullptr
    QueueNode* next;

    //Constructor used to create a new Queue node
    QueueNode(Passenger p = Passenger());
};

/*[Queue] PassengerQueue manages the waiting list for a train, it has a 
first in first out approach, so the passenger who joings first is the first to get 
an available seat*/
class PassengerQueue {
private:
    //points to the front of the queue so the passenger who was added first (waited the longest)
    QueueNode* frontNode;
    //points to the back of the queue so the passenger who was added most recently
    QueueNode* rearNode;

public:
    //constructor to create an empty passenger queue
    PassengerQueue();
    //checks if the queue is empty and returns true if so

    bool empty();
    //adds a passenger to the back of the queue
    void push(Passenger p);
    //Returns the passenger at the front of the queue without removing them
    Passenger front();
    //removes the passenger at the front of the queue
    void pop();
    //displays all the passengers in the waiting list
    void display();
    //Destructor
    ~PassengerQueue();
};

#endif