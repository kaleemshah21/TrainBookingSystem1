#include "CancellationRecord.h"
/*constructor for CancellationRecord class, this creates one cancellation record that
stores the details of a booking that has been cancelled

This is stored in the cancellation stack so the system can display the history and undo the most
recent cancellation*/
CancellationRecord::CancellationRecord(Passenger p, int seat) {
    //stores the cancelled passenger details and seat number
    passenger = p;
    seatNumber = seat;
}