#include "BookingNode.h"

/*constructor for the BookingNode class, this creates a node for the confirmed
bookings linked list*/
BookingNode::BookingNode(Passenger p, int seat) {
    //stores the passenger object and assigned seat number in this booking node
    //and then sets next to nullptr because the node doesnt point to another yet
    passenger = p;
    seatNumber = seat;
    next = nullptr;
}