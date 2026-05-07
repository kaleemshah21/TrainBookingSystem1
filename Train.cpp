#include <iostream>
#include "Train.h"
#include "TrainException.h"

using namespace std;

/*Constructor for Train
a train object manages the booking processes for 1 train
[linked list]
head stores the first BookingNode in the confirmed booking linked list
[Queue]
Waiting list to store passengers on the waiting list
[Stack]
cancelHistory stores the cancelled bookings so the most recent cancellation can 
be undone*/
Train::Train(int id, string dest, int cap) {
    TrainException::validateTrainID(id);
    TrainException::validateCapacity(cap);

    if (dest == "") {
        throw TrainException("Destination cannot be empty.");
    }

    //stores trainID, destination, capacity, starts train with no bookings, and sets the 
    //bookings linked list to empty

    trainID = id;
    destination = dest;
    capacity = cap;
    bookedSeats = 0;
    head = nullptr;
}

//returns trainID
int Train::getTrainID() {
    return trainID;
}

//returns destination
string Train::getDestination() {
    return destination;
}

//returns max capacity of the train
int Train::getCapacity() {
    return capacity;
}
//returns number of currently booked seats
int Train::getBookedSeats() {
    return bookedSeats;
}
//searches the bookings linked list to check whether a passenger is already booked on the train
//this is O(n) time complexity as it might need to check every booking node
bool Train::isPassengerBooked(int id) {
    BookingNode* temp = head;

    while (temp != nullptr) {
        if (temp->passenger.id == id) {
            return true;
        }

        temp = temp->next;
    }

    return false;
}

//finds the next available seat number, this checks all confirmed bookings and marks the seats as used
//then returns the first unused seat
int Train::getNextSeatNumber() {
    bool* usedSeats = new bool[capacity + 1];

    for (int i = 1; i <= capacity; i++) {
        usedSeats[i] = false;
    }

    BookingNode* temp = head;

    while (temp != nullptr) {
        usedSeats[temp->seatNumber] = true;
        temp = temp->next;
    }

    for (int i = 1; i <= capacity; i++) {
        if (!usedSeats[i]) {
            delete[] usedSeats;
            return i;
        }
    }

    delete[] usedSeats;
    return -1;
}

//Books a passenger onto the train, if the train has space, a new bookingNode is created and inserted
//at the head of the confimed bookings linked list
//if the train is full, the passenger is pushed to the waiting list queue
void Train::bookSeat(Passenger p) {
    TrainException::validatePassengerID(p.id);
    TrainException::validatePassengerName(p.name);

    if (isPassengerBooked(p.id)) {
        throw TrainException("Passenger is already booked on this train.");
    }

    if (bookedSeats < capacity) {
        int seat = getNextSeatNumber();

        if (seat == -1) {
            throw TrainException("No available seat found.");
        }

        BookingNode* newNode = new BookingNode(p, seat);
        newNode->next = head;
        head = newNode;

        bookedSeats++;

        cout << p.name << " booked successfully on Train "
            << trainID << " with seat number " << seat << ".\n";
    }
    else {
        waitingList.push(p);

        cout << "Train is full. " << p.name
            << " added to waiting list.\n";
    }
}

//Cancels a confirmed booking
/*the confirmed bookings linked list is searched for the passenger, if found the BookingNode is removed by 
changing the pointers

the cancelled booking is pushed onto the cancellation stack

if there is a waiting passenger, the first passsenger in the queue is moved to the bookings
linked list*/
void Train::cancelBooking(int passengerId) {
    //validates passenger ID
    TrainException::validatePassengerID(passengerId);

    if (head == nullptr) {
        throw TrainException("There are no confirmed bookings to cancel.");
    }

    BookingNode* temp = head;
    BookingNode* previous = nullptr;

    //traverses the list until the passenger is found or the end is reached
    while (temp != nullptr && temp->passenger.id != passengerId) {
        previous = temp;
        temp = temp->next;
    }

    //if temp is nullptr then a passenger was not found
    if (temp == nullptr) {
        throw TrainException("Booking not found.");
    }
    //removes the bookingNode from the linked list
    //if the previous is nullptr then the node being removed is the head,
    //otherwise previous skips over temp and links to temps next node
    if (previous == nullptr) {
        head = head->next;
    }
    else {
        previous->next = temp->next;
    }
    //displays a confirmation message
    cout << temp->passenger.name << "'s booking has been cancelled.\n";

    /*stores the cancelled passenger and seat number in the stack and allows the cancellation
    to appear in the cancellation history to support the undo feature*/

    cancelHistory.push(CancellationRecord(temp->passenger, temp->seatNumber));

    //deletes the removed node from memory and decreases the confirmed booked seat count
    delete temp;
    bookedSeats--;

    /*if there are passengers in the waiting list queue, the passeger at the front of the 
    queue is moved into the confirmed bookings linked list*/
    if (!waitingList.empty()) {
        Passenger nextPassenger = waitingList.front();
        waitingList.pop();

        int seat = getNextSeatNumber();

        if (seat == -1) {
            throw TrainException("No available seat found for waiting passenger.");
        }

        BookingNode* newNode = new BookingNode(nextPassenger, seat);
        newNode->next = head;
        head = newNode;

        bookedSeats++;

        cout << nextPassenger.name
            << " moved from waiting list to confirmed booking.\n";
    }
}

// Unodoes the most recent cancelled booking
/*[stack pop] the most recent cancellation is removed from the stack
if the train has space the passenger is rebooked into the linked list for bookings
if the train is full, the passenger is added back to the waiting list*/
void Train::undoLastCancellation() {
    if (cancelHistory.empty()) {
        throw TrainException("No cancellation to undo.");
    }

    CancellationRecord record = cancelHistory.pop();

    if (isPassengerBooked(record.passenger.id)) {
        throw TrainException("Cannot undo. Passenger is already booked.");
    }

    if (bookedSeats < capacity) {
        int seat = getNextSeatNumber();

        if (seat == -1) {
            throw TrainException("No available seat found.");
        }

        BookingNode* newNode = new BookingNode(record.passenger, seat);
        newNode->next = head;
        head = newNode;

        bookedSeats++;

        cout << "Undo successful. " << record.passenger.name
            << " has been rebooked on Train " << trainID
            << " with seat number " << seat << ".\n";
    }
    else {
        waitingList.push(record.passenger);

        cout << "Train is currently full. " << record.passenger.name
            << " has been added back to the waiting list.\n";
    }
}
//displays all the confirmed bookings for this train
//the function starts at the head and traverses each next pointer until the end of the linked list

void Train::displayConfirmedBookings() {
    cout << "\nConfirmed bookings for Train " << trainID
        << " to " << destination << ":\n";

    if (head == nullptr) {
        cout << "No confirmed bookings.\n";
        return;
    }

    BookingNode* temp = head;

    while (temp != nullptr) {
        cout << "Passenger ID: " << temp->passenger.id
            << ", Name: " << temp->passenger.name
            << ", Seat: " << temp->seatNumber << "\n";

        temp = temp->next;
    }
}

// displays the watiing list for the train, uses passengerQueue display function to show the passengers
//from front to rear
void Train::displayWaitingList() {
    cout << "\nWaiting list for Train " << trainID << ":\n";
    waitingList.display();
}

/*displays the cancellation history for the train
uses the CancellationStack display function to show the most recent cancellations first*/
void Train::displayCancellationHistory() {
    cout << "\nCancellation History for Train " << trainID << ":\n";
    cancelHistory.display();
}

/*displays the status of the train, such as basic train details, bookings, waiting list and cancellation history*/
void Train::displayTrainStatus() {
    cout << "\n=============================\n";
    cout << "Train ID: " << trainID << "\n";
    cout << "Destination: " << destination << "\n";
    cout << "Capacity: " << capacity << "\n";
    cout << "Booked Seats: " << bookedSeats << "\n";
    cout << "Available Seats: " << capacity - bookedSeats << "\n";
    cout << "=============================\n";

    displayConfirmedBookings();
    displayWaitingList();
    displayCancellationHistory();
}

//destructor for train
Train::~Train() {
    BookingNode* temp = head;

    while (temp != nullptr) {
        BookingNode* nodeToDelete = temp;
        temp = temp->next;
        delete nodeToDelete;
    }
}