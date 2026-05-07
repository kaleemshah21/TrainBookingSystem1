#include "Passenger.h"

/*constructor for the passenger class
this creates one passenger object by storing their ID and name, passenger objects are used 
in confirmed bookings, waiting list queue, and the cancellation records*/
Passenger::Passenger(int passengerId, string passengerName) {
    //stores the passenger ID and name
    id = passengerId;
    name = passengerName;
}