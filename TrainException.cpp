#include "TrainException.h"

/*Constructor for TrainException
this stores the error message that will be displayed when an excpetion gets thrown
takes a parameter of error message which is the string explaining what went wrong*/

TrainException::TrainException(string errorMessage) {
    message = errorMessage;
}
//returns the stored error message, this overrides the standard exception what() function
//so the custom message cna be displayed using e.what()
const char* TrainException::what() const noexcept {
    return message.c_str();
}

//Validates the trainID, a valid train ID is greater than 0
//throws an exception if the trainID is invalid
void TrainException::validateTrainID(int trainID) {
    if (trainID <= 0) {
        throw TrainException("Train ID must be greater than 0.");
    }
}

//validates the passenger ID, must be greater than 0, throws an exception if invalid
void TrainException::validatePassengerID(int passengerID) {
    if (passengerID <= 0) {
        throw TrainException("Passenger ID must be greater than 0.");
    }
}

//Validates the name of a passenger, must not be empty, throws an exception if so
void TrainException::validatePassengerName(string passengerName) {
    if (passengerName == "") {
        throw TrainException("Passenger name cannot be empty.");
    }
}
//Validates the train capcacity, must be greater tha 0 and throws an exception otherwise
void TrainException::validateCapacity(int capacity) {
    if (capacity <= 0) {
        throw TrainException("Train capacity must be greater than 0.");
    }
}
//validates the menu choices that the user enteres
void TrainException::validateMenuChoice(int choice) {
    if (choice < 1 || choice > 10) {
        throw TrainException("Invalid menu choice. Please enter a number between 1 and 10.");
    }
} 