#include <iostream>
#include <string>
#include <limits>
#include "TrainSystem.h"
#include "Passenger.h"
#include "TrainException.h"

using namespace std;

/*validates whether the user has inputted the correct data type, if an integer is expected
but a string is entered, then cin.fail() is true and so if there is an invalid input, then 
a TrainException is thrown*/

void validateInput() {
    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        throw TrainException("Invalid input. Please enter the correct data type.");
    }
}

/*main is the start of the system, it craetes the TrainSystem object and adds sample trains for testing
as well as displays the menu, takes user input and call the functions*/
int main() {
    /*creates the TrainSystem object
    [Hash Table use]
    TrainSystem contains the TrainHashMap, this stores and manages all trains using the IDs as keys*/
    TrainSystem system;

    //adds the initial trains into the system which are placed in the hash map
    //the try catch is used to handle validation
    try {
        system.addTrain(101, "London", 2);
        system.addTrain(102, "Manchester", 3);
        system.addTrain(103, "Birmingham", 1);
    }
    catch (TrainException& e) {
        cout << "Error: " << e.what() << "\n";
    }
    //stores the users menu choice
    int choice = 0;

    //menu loop which continues until the user enteres 6 to exit
    do {
        try {
            cout << "\n";
            cout << "========================================\n";
            cout << "           TRAIN BOOKING SYSTEM          \n";
            cout << "========================================\n";
            cout << "  1. Display all trains\n";
            cout << "  2. Book a seat\n";
            cout << "  3. Cancel a booking\n";
            cout << "  4. Display train status\n";
            cout << "  5. Undo last cancellation\n";
            cout << "  6. Add a train\n";
            cout << "  7. Display all bookings\n";
            cout << "  8. Search passenger booking\n";
            cout << "  9. Display available seats\n";
            cout << " 10. Exit\n";
            cout << "----------------------------------------\n";
            cout << "Enter your choice: ";
            cin >> choice;

            //checks if the input is the correct data type
            validateInput();
            //ensures the input is within the correct range
            TrainException::validateMenuChoice(choice);


            //option 1 displays all trains that are stored in the TrainHashMap
            if (choice == 1) {
                system.displayAllTrains();
            }
            //option 2 book a seat, gets the correct train using the hash table, then adds the passenger
            //to the confirmed bookings linked list or the waiting queue
            else if (choice == 2) {
                int trainId;
                int passengerId;
                string passengerName;

                cout << "Enter train ID: ";
                cin >> trainId;
                validateInput();

                Train* train = system.getTrain(trainId);

                cout << "Enter passenger ID: ";
                cin >> passengerId;
                validateInput();

                cout << "Enter passenger name: ";
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                getline(cin, passengerName);

                Passenger p(passengerId, passengerName);
                train->bookSeat(p);
            }
            //option 3 cancel a booking, the system finds the train, and then removes the passenger
            //from the confirmed bookings linked list. the cancelleation is then pushed onto the cancellation
            //stack
            else if (choice == 3) {
                int trainId;
                int passengerId;

                cout << "Enter train ID: ";
                cin >> trainId;
                validateInput();
                
                //[Hash Table Lookup]
                //finds teh train by ID using the TrainHashMap

                Train* train = system.getTrain(trainId);

                cout << "Enter passenger ID to cancel: ";
                cin >> passengerId;
                validateInput();

                //Cancels the bookng, passenger removed from confiremd booking linked list
                //cancellation is pushed onto teh stack, if someone is waiting,the front passenger
                //in the queue is moved into the linked list

                train->cancelBooking(passengerId);
            }

            //option 4 display train status
            //this shows the train details, bookings, waiting list and the cancellation history
            else if (choice == 4) {
                int trainId;

                cout << "Enter train ID: ";
                cin >> trainId;
                validateInput();

                Train* train = system.getTrain(trainId);

                train->displayTrainStatus();
            }

            /*option 5, undo last cancellation
            the system pops the most recent cancellation from the stack and tries to rebook the passenger*/
            else if (choice == 5) {
                int trainId;

                cout << "Enter train ID: ";
                cin >> trainId;
                validateInput();

                Train* train = system.getTrain(trainId);

                train->undoLastCancellation();
            }
            //option 6, add a train, prompts the user to enter train details to add a train object
            else if (choice == 6) {
                int trainId;
                int capacity;
                string destination;

                cout << "Enter new train ID: ";
                cin >> trainId;
                validateInput();
                TrainException::validateTrainID(trainId);

                cout << "Enter destination: ";
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                getline(cin, destination);

                if (destination == "") {
                    throw TrainException("Destination cannot be empty.");
                }

                cout << "Enter train capacity: ";
                cin >> capacity;
                validateInput();
                TrainException::validateCapacity(capacity);

                system.addTrain(trainId, destination, capacity);
            }
            else if (choice == 7) {
                system.displayAllBookings();
            }
            /*Option 8, Search passenger booking.
            [Linked List Search]
            The program retrieves the train using the hash table, then searches
            the confirmed bookings linked list for the passenger ID*/
            else if (choice == 8) {
                int trainId;
                int passengerId;

                cout << "Enter train ID: ";
                cin >> trainId;
                validateInput();
                TrainException::validateTrainID(trainId);

                Train* train = system.getTrain(trainId);

                cout << "Enter passenger ID to search: ";
                cin >> passengerId;
                validateInput();
                TrainException::validatePassengerID(passengerId);

                if (train->isPassengerBooked(passengerId)) {
                    cout << "Passenger " << passengerId
                        << " is booked on Train " << trainId << ".\n";
                }
                else {
                    cout << "Passenger " << passengerId
                        << " is not booked on Train " << trainId << ".\n";
                }
            }
            /*
            Option 9, Display available seats
            [Hash Table Lookup]
            The train is retrieved using the train ID.
            The available seats are calculated by subtracting booked seats
            from the train capacity.*/
            else if (choice == 9) {
                int trainId;

                cout << "Enter train ID: ";
                cin >> trainId;
                validateInput();
                TrainException::validateTrainID(trainId);

                Train* train = system.getTrain(trainId);

                int availableSeats = train->getCapacity() - train->getBookedSeats();

                cout << "Train " << trainId << " has "
                    << availableSeats << " available seat(s).\n";
                    }
            //option 10 ends the program
            else if (choice == 10) {
                        cout << "Exiting program...\n";
                        }
            
            
           
        }
        catch (TrainException& e) {
            cout << "Error: " << e.what() << "\n";
        }

       
    } 
    while (choice != 10);

    return 0;
}