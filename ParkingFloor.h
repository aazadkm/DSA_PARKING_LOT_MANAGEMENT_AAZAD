#ifndef PARKINGFLOOR_H
#define PARKINGFLOOR_H

#include <vector>
#include <iostream>
#include "ParkingSpot.h"
#include "Vehicle.h"
using namespace std;

class ParkingFloor {
private:
    int floorId;
    vector<ParkingSpot> spots;

public:
    ParkingFloor(int id, int numCarSpots, int numBikeSpots) {
        floorId = id;
        int spotNumber = 1;

        for (int i = 0; i < numCarSpots; i++) {
            spots.push_back(ParkingSpot(spotNumber, "car"));
            spotNumber++;
        }
        for (int i = 0; i < numBikeSpots; i++) {
            spots.push_back(ParkingSpot(spotNumber, "bike"));
            spotNumber++;
        }
    }

    int getFloorId() {
        return floorId;
    }

    // Tries to park on this floor. Returns the spot number if successful, -1 if not.
    int parkVehicle(Vehicle* vehicle) {
        for (int i = 0; i < spots.size(); i++) {
            if (spots[i].isFree() && spots[i].matchesType(vehicle->getVehicleType())) {
                spots[i].occupy(vehicle);
                return spots[i].getSpotNumber();
            }
        }
        return -1;
    }

    // Tries to remove a vehicle by plate. Returns spot number if found, -1 if not.
    int unparkVehicle(string licensePlate) {
        for (int i = 0; i < spots.size(); i++) {
            if (!spots[i].isFree() && spots[i].getParkedVehicle()->getLicensePlate() == licensePlate) {
                int spotNum = spots[i].getSpotNumber();
                spots[i].vacate();
                return spotNum;
            }
        }
        return -1;
    }

    void displayStatus() {
        cout << "-- Floor " << floorId << " --" << endl;
        for (int i = 0; i < spots.size(); i++) {
            cout << "  Spot " << spots[i].getSpotNumber()
                 << " [" << spots[i].getSpotType() << "] : "
                 << (spots[i].isFree() ? "Free" : "Occupied") << endl;
        }
    }
};

#endif