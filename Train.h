#ifndef TRAIN_H
#define TRAIN_H

/*includes string so destinations can be stored
includes passenger so passengers can be booked
includes BookingNode for the confirmed bookings linked list
incudes passengerQueue for the waiting list
Includes CancellationStack for cancellation history and undo*/
#include <string>
#include "Passenger.h"
#include "BookingNode.h"
#include "PassengerQueue.h"
#include "CancellationStack.h"

using namespace std;

/*train represents one train in the booking system*/
class Train {
private:
    /*stores the unique ID, desitination, Capacity and current number of 
    confirmed booked seats*/
    int trainID;
    string destination;
    int capacity;
    int bookedSeats;
    //[Linked List] 
    //points to the first BookingNode in the bookings linked list, if no bookings, then
    //head is nullptr
    BookingNode* head;
    //[Queue]
    //Stores passengers waiting for a seat when the train is full
    PassengerQueue waitingList;
    //[Stack]
    //stores cancelled bookings so the most recent cancellation can be undone
    CancellationStack cancelHistory;


public:
    /*constructor for creating train objects*/
    Train(int id = 0, string dest = "", int cap = 0);

    //returns train id, then destination, then train capacity, then number of booked seats
    int getTrainID();
    string getDestination();
    int getCapacity();
    int getBookedSeats();

    //checks whether a passenger is already booked on this train
    bool isPassengerBooked(int id);
    //finds and returns the next available seat number
    int getNextSeatNumber();

    //books a passenger on to the train
    //if full passenger is added to the waiting queue
    void bookSeat(Passenger p);
    //Cancels a booking, this gets added to the cancellation stack
    void cancelBooking(int passengerId);
    //undoes the most recent cancellation using the cancellation stack
    void undoLastCancellation();
    //displays all bookings in the linked list
    void displayConfirmedBookings();
    //displays the waiting list queue
    void displayWaitingList();
    //displays the cancellation history
    void displayCancellationHistory();
    //displays train details
    void displayTrainStatus();
    //destructor
    ~Train();
};

#endif