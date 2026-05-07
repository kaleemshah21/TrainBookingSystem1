#include <iostream>
#include "TrainHashMap.h"
#include "TrainException.h"

using namespace std;

/*constructor for TrainHashNode
[Hash Table Node]
each trainhashnode stores one train inside the hash table, it stores the train ID
as the key, a pointer to the train object and a next pointer for collision handling*/
TrainHashNode::TrainHashNode(int k, Train* v) {
    //stores the train id which is used as the key, stores the pointer to the train object and sets next to nullptr
    key = k;
    value = v;
    next = nullptr;
}

/*constructor for TrainHashMap
[Hash Table]
the hash table stores the train using their ID as the key, each table position starts
as nullptr as no trains have been added yet*/
TrainHashMap::TrainHashMap() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        table[i] = nullptr;
    }
}

/*calculates the hash table index for a train ID
the modulo operation maps the train ID to an index in the table*/
int TrainHashMap::hashFunction(int key) {
    return key % TABLE_SIZE;
}

/*checks if the train ID already exists in the hash table, this function hashes the key to find the
correct table index, if multiple trains are stored at that index, it searches through the linked list chain,
returns true if the ID already exists
and returns false if the train ID is not found*/
bool TrainHashMap::containsKey(int key) {
    TrainException::validateTrainID(key);

    int index = hashFunction(key);
    TrainHashNode* temp = table[index];

    while (temp != nullptr) {
        if (temp->key == key) {
            return true;
        }

        temp = temp->next;
    }

    return false;
}

/*inserts the new train into the hash table
the train id is hashed to find table index, if another train exists at the same index, then the
new node is inserted at the front of the linked list chain
this is the seperate chaining method to handle collisions*/
void TrainHashMap::insert(int key, Train* value) {
    TrainException::validateTrainID(key);

    if (value == nullptr) {
        throw TrainException("Cannot insert an empty train.");
    }

    int index = hashFunction(key);

    TrainHashNode* newNode = new TrainHashNode(key, value);
    newNode->next = table[index];
    table[index] = newNode;
}

/*retrieves a train from the hash table using its ID, the ID is hashed to find the right table index, if collision
happens then the linked list chian at the index is searched, returns train* if a matching train is found
and returns nullptr if no train with that id exists*/
Train* TrainHashMap::get(int key) {
    TrainException::validateTrainID(key);

    int index = hashFunction(key);
    TrainHashNode* temp = table[index];

    while (temp != nullptr) {
        if (temp->key == key) {
            return temp->value;
        }

        temp = temp->next;
    }

    return nullptr;
}

//displays all trains stored in the hash table, it loops through every table index and then each linked list chain to display
//every train that is stored
void TrainHashMap::displayAll() {
    bool foundAny = false;

    for (int i = 0; i < TABLE_SIZE; i++) {
        TrainHashNode* temp = table[i];

        while (temp != nullptr) {
            foundAny = true;

            cout << "Train ID: " << temp->value->getTrainID()
                << ", Destination: " << temp->value->getDestination()
                << ", Capacity: " << temp->value->getCapacity()
                << ", Booked: " << temp->value->getBookedSeats()
                << "\n";

            temp = temp->next;
        }
    }

    if (!foundAny) {
        cout << "No trains available.\n";
    }
}

/*Displays confirmed bookings for every train that is stored in the hash table.

    [Hash Table Traversal]
    Loops through each table index and each linked list chain
    For every train found, it calls displayConfirmedBookings()*/
void TrainHashMap::displayAllBookings() {
    bool foundAny = false;

    for (int i = 0; i < TABLE_SIZE; i++) {
        TrainHashNode* temp = table[i];

        while (temp != nullptr) {
            foundAny = true;

            temp->value->displayConfirmedBookings();

            temp = temp->next;
        }
    }

    if (!foundAny) {
        cout << "No trains available.\n";
    }
}

//destructor for TrainHashMap, deletes every TrainHashNode in every chain, and deletes train objects stored inside each node
TrainHashMap::~TrainHashMap() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        TrainHashNode* temp = table[i];

        while (temp != nullptr) {
            TrainHashNode* nodeToDelete = temp;
            temp = temp->next;

            delete nodeToDelete->value;
            delete nodeToDelete;
        }

        table[i] = nullptr;
    }
}

