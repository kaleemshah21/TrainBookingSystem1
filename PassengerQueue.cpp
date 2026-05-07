#include <iostream>
#include "PassengerQueue.h"
#include "TrainException.h"

using namespace std;
//[Queue Node]
/*Constructor for QueueNode
each queunode stores 1 passenger object and a pointer to the next in the waiting list*/
QueueNode::QueueNode(Passenger p) {
    data = p;
    next = nullptr;
}

//[Queue]
/*Constructor for PassengerQueue
this is the waiting list for a train, it starts empty so frontNode and rearNode are set to nullptr*/
PassengerQueue::PassengerQueue() {
    frontNode = nullptr;
    rearNode = nullptr;
}

//checks if the waiting list queue is empty, true if no passengers in the queue
//false if at least one passenger is in the queue
bool PassengerQueue::empty() {
    return frontNode == nullptr;
}

//[Queue Push]
//This has First In First Out behaviour so new passengers are added to the rear of the queue
//this is O(1) complexity as rearNode gives direct access to the back of the queue
void PassengerQueue::push(Passenger p) {
    QueueNode* newNode = new QueueNode(p);
    //if rearNode is nullptr then the queue is empty, so the new node becomes both front and rear
    //of the queue
    if (rearNode == nullptr) {
        frontNode = newNode;
        rearNode = newNode;
    }
    else {
        //Links the current rear node to the new node and updates rearNode so the new node 
        //becomes the back of the queue
        rearNode->next = newNode;
        rearNode = newNode;
    }
}
//this returns the passenger who is at the front of the queue and throws an exception if the 
//waiting list is empty
Passenger PassengerQueue::front() {
    if (empty()) {
        throw TrainException("Waiting list is empty.");
    }

    return frontNode->data;
}
//[Queue Pop]
/*Removes the passenger at the front of the queue, this follows FIFO behaviour so the passenger 
who joined the queue first is removed
this is O(1) as the frontNode gives access to the front of the queue*/
void PassengerQueue::pop() {
    //stops from removing from an empty queue
    if (empty()) {
        throw TrainException("Cannot remove from an empty waiting list.");
    }

    //stores the current front node temporarily, then moves frontNode to the next passenger
    //in the queue
    QueueNode* temp = frontNode;
    frontNode = frontNode->next;
    delete temp;

    if (frontNode == nullptr) {
        rearNode = nullptr;
    }
}

/*displays all the passengers currently in the waiting list
the queue is displayed from the frontNode to rearNode so they appear
in the order they will recieve seats when available*/
void PassengerQueue::display() {
    if (empty()) {
        cout << "Waiting list is empty.\n";
        return;
    }

    QueueNode* temp = frontNode;

    while (temp != nullptr) {
        cout << "Passenger ID: " << temp->data.id
            << ", Name: " << temp->data.name << "\n";
        temp = temp->next;
    }
}

//Destructor for passengerqueue, this deletes all queueNode objectes in the watiing list
PassengerQueue::~PassengerQueue() {
    while (frontNode != nullptr) {
        QueueNode* temp = frontNode;
        frontNode = frontNode->next;
        delete temp;
    }

    rearNode = nullptr;
}