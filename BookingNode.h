#pragma once
#ifndef BOOKING_NODE_H
#define BOOKING_NODE_H

//Includes the passenger class so that each booking node can store their details
#include "Passenger.h"

//[Linked List Node]
//bookingnode represents one confirmed booking in the linked list
class BookingNode {
public:
    //stores the passenger who has booked a seat
    Passenger passenger;
    //stores the seat number assigned to this passenger
    int seatNumber;
    //Points to the next booking node in the linked list, if its 
    //the last node then it will be nullptr
    BookingNode* next;
    //Constructor to create a new booking node, stores passenger, seat number and sets next
    //to nullptr in the cpp file
    BookingNode(Passenger p = Passenger(), int seat = 0);
};

#endif