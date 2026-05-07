#include <iostream>
#include "TrainSystem.h"
#include "TrainException.h"

using namespace std;

/*Adds a new train to the train bookings system

[Hash Table Insert]
TrainSystem stores all the trains inside the hash map, the trainID is used as the key, and the train object
is stored as the value
validation is used to make sure train details are correct before adding a train*/
void TrainSystem::addTrain(int id, string destination, int capacity) {
    //validates the id is greater than 0 and same with capcacity
    TrainException::validateTrainID(id);
    TrainException::validateCapacity(capacity);


    //validates that destination is not empty and a train with this id doesnt aready exist
    //in the hash table
    if (destination == "") {
        throw TrainException("Destination cannot be empty.");
    }

    if (trains.containsKey(id)) {
        throw TrainException("Train with this ID already exists.");
    }

    //creates a new train object dynamically
    //then inserts the new train into the TrainHashMap using the ID as the key
    Train* newTrain = new Train(id, destination, capacity);
    trains.insert(id, newTrain);
    //confirmation message to show its been added successfully
    cout << "Train " << id << " added successfully.\n";
}

//[Hash Table Lookup]
//gets a train from the system using its ID, the TrainSystem calls TrainHashMap::get() to 
//search for the train

//Returns Train* if it exists and throws trainExeption if its invalid or not found
Train* TrainSystem::getTrain(int id) {
    TrainException::validateTrainID(id);

    Train* train = trains.get(id);

    if (train == nullptr) {
        throw TrainException("Train not found.");
    }

    return train;
}

/*Displays all confirmed bookings for all the trains in the system

    [Hash Table Traversal]
    Calls TrainHashMap::displayAllBookings(), which loops through all trains
    and displays each train's confirmed bookings*/
void TrainSystem::displayAllBookings() {
    cout << "\nAll confirmed bookings:\n";
    trains.displayAllBookings();
}

//displays all trains stored in the system
//[Hash Table Traversal] calls TrainHashMap::DisplayAll() which loops through the hash table
//and displays each train strored in the table
void TrainSystem::displayAllTrains() {
    cout << "\nAvailable trains:\n";
    trains.displayAll();
}