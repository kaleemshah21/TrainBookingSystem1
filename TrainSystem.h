#pragma once
#ifndef TRAIN_SYSTEM_H
#define TRAIN_SYSTEM_H

#include <string>
#include "TrainHashMap.h"

using namespace std;
/*TrainSystem is the main manager class for the system
it stores all the trains inside a hash map, allowing trains to be added,
searched by ID and displayed*/
class TrainSystem {
private:
    //hash table, stores all train objects using ID as the key
    TrainHashMap trains;

public:
    //add train adds a new train to the hash table,
    //get train finds train by ID
    //displayalltrains, shows all trains in the system
    void addTrain(int id, string destination, int capacity);
    Train* getTrain(int id);
    void displayAllTrains();
    void displayAllBookings();
};

#endif