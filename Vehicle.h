#ifndef VEHICLE_H
#define VEHICLE_H

#include <string>
using namespace std;

class Vehicle {
private:
    string licensePlate;
    string ownerName;
    string vehicleType;  // "car" or "bike"

public:
    Vehicle(string plate, string owner, string type) {
        licensePlate = plate;
        ownerName = owner;
        vehicleType = type;
    }

    string getLicensePlate() {
        return licensePlate;
    }

    string getOwnerName() {
        return ownerName;
    }

    string getVehicleType() {
        return vehicleType;
    }
};

#endif