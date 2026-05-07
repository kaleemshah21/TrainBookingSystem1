#ifndef TRAIN_EXCEPTION_H
#define TRAIN_EXCEPTION_H

#include <iostream>
#include <string>
#include <exception>

using namespace std;

//handles validation errors and system error messages
class TrainException : public exception {
private:
    //stores the message
    string message;

public:
    //constructor and what() funtion,
    // allows custom error message to be created and displayed
    TrainException(string errorMessage);

    const char* what() const noexcept override;

    //validation functions used to check user input and stop invalid data like
    //empty names and invalid menu choices
    static void validateTrainID(int trainID);
    static void validatePassengerID(int passengerID);
    static void validatePassengerName(string passengerName);
    static void validateCapacity(int capacity);
    static void validateMenuChoice(int choice);
};

#endif