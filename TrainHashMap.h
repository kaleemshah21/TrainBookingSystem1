#pragma once
#ifndef TRAIN_HASH_MAP_H
#define TRAIN_HASH_MAP_H

#include "Train.h"

/*[Hash Table Node]
TrainHashNode stores one train within the hash table
the key is the train ID and the value is the pointer to the train object. next
is used for seperate chaining when collisions happen*/
class TrainHashNode {
public:
    int key;
    Train* value;
    TrainHashNode* next;

    TrainHashNode(int k = 0, Train* v = nullptr);
};
/*[Hash Table] TrainHashMap stores and manages all trains using their ID as the key
it uses a fixed size table and a hash function to calculate where each train should
be stored. Collisions are handles using linked lists through the next pointer*/

class TrainHashMap {
private:
    static const int TABLE_SIZE = 10;
    TrainHashNode* table[TABLE_SIZE];

    int hashFunction(int key);

public:
    /*hash map operations, containsKey checks if the train exists
    insert addsa  train
    get retrieves a train by ID
    display all shows all trains*/
    TrainHashMap();

    bool containsKey(int key);
    void insert(int key, Train* value);
    Train* get(int key);
    void displayAll();
    void displayAllBookings();

    ~TrainHashMap();
};

#endif