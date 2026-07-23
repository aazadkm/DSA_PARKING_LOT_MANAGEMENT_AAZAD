#ifndef PARKINGSPOT_H
#define PARKINGSPOT_H

#include "Vehicle.h"
#include <string>
using namespace std;

class ParkingSpot {
private:
    int spotNumber;
    bool isOccupied;
    string spotType;  // "car" or "bike"
    Vehicle* parkedVehicle;

public:
    ParkingSpot(int number, string type) {
        spotNumber = number;
        spotType = type;
        isOccupied = false;
        parkedVehicle = nullptr;
    }

    bool isFree() {
        return !isOccupied;
    }

    bool matchesType(string vehicleType) {
        return spotType == vehicleType;
    }

    void occupy(Vehicle* vehicle) {
        isOccupied = true;
        parkedVehicle = vehicle;
    }

    void vacate() {
        isOccupied = false;
        parkedVehicle = nullptr;
    }

    int getSpotNumber() {
        return spotNumber;
    }

    string getSpotType() {
        return spotType;
    }

    Vehicle* getParkedVehicle() {
        return parkedVehicle;
    }
};

#endif