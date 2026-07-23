#include <iostream>
#include <string>
#include "ParkingLot.h"
#include "Vehicle.h"
using namespace std;

int main() {
    int numFloors, carSpots, bikeSpots;

    cout << "===== PARKING LOT SETUP =====" << endl;
    cout << "Enter number of floors: ";
    cin >> numFloors;
    cout << "Enter car spots per floor: ";
    cin >> carSpots;
    cout << "Enter bike spots per floor: ";
    cin >> bikeSpots;

    ParkingLot lot(numFloors, carSpots, bikeSpots);

    int choice;
    do {
        cout << "\n===== PARKING LOT MENU =====" << endl;
        cout << "1. Park a vehicle" << endl;
        cout << "2. Unpark a vehicle" << endl;
        cout << "3. Display lot status" << endl;
        cout << "4. Display history" << endl;
        cout << "5. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            string plate, owner, type, gate;
            cout << "Enter license plate: ";
            cin >> plate;
            cout << "Enter owner name: ";
            cin >> owner;
            cout << "Enter vehicle type (car/bike): ";
            cin >> type;
            cout << "Enter entry gate: ";
            cin >> gate;

            Vehicle* v = new Vehicle(plate, owner, type);
            lot.parkVehicle(v, gate);
        }
        else if (choice == 2) {
            string plate, gate;
            cout << "Enter license plate to unpark: ";
            cin >> plate;
            cout << "Enter exit gate: ";
            cin >> gate;

            lot.unparkVehicle(plate, gate);
        }
        else if (choice == 3) {
            lot.displayStatus();
        }
        else if (choice == 4) {
            lot.displayHistory();
        }
        else if (choice == 5) {
            cout << "Exiting. Goodbye!" << endl;
        }
        else {
            cout << "Invalid choice, try again." << endl;
        }

    } while (choice != 5);

    return 0;
}