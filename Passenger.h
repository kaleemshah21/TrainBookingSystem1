#ifndef PASSENGER_H
#define PASSENGER_H

#include <string>
using namespace std;

/*passenger stores the basic details of one passenger, this class is used
throughout the system with BookingNode for bookings, QueueNode for Waiting list and
CancellationRecord for cancelled bookings*/
class Passenger {
public:
    //stores passenger ID and name 
    int id;
    string name;
    //constructor for creating a passenger object
    Passenger(int passengerId = 0, string passengerName = "");
};

#endif