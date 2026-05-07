#pragma once
#ifndef CANCELLATION_RECORD_H
#define CANCELLATION_RECORD_H
//includes the passenger class so the cancellation record can store the passenger details
#include "Passenger.h"

/*CancellationRecord stores the details of one cancelled booking
its used by the cancellation stack so the system keeps a history of the bookings 
that have been cancelled and used to support the undo feature*/
class CancellationRecord {
public:
    //stores passsenger whose booking was cancelled and the seat number
    Passenger passenger;
    int seatNumber;

    //constructor to create a cancellation record
    CancellationRecord(Passenger p = Passenger(), int seat = 0);
};

#endif