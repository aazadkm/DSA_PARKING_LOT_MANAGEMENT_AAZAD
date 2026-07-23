#ifndef PARKINGLOT_H
#define PARKINGLOT_H

#include <vector>
#include <string>
#include <iostream>
#include <unordered_map>
#include "ParkingFloor.h"
#include "Vehicle.h"
#include "Ticket.h"
using namespace std;

class ParkingLot {
private:
    vector<ParkingFloor> floors;
    unordered_map<string, Ticket> activeTickets;
    vector<Ticket> ticketHistory;

    double getRatePerHour(string vehicleType) {
        if (vehicleType == "car") return 20.0;
        if (vehicleType == "bike") return 10.0;
        return 15.0;
    }

public:
    ParkingLot(int numFloors, int carSpotsPerFloor, int bikeSpotsPerFloor) {
        for (int i = 1; i <= numFloors; i++) {
            floors.push_back(ParkingFloor(i, carSpotsPerFloor, bikeSpotsPerFloor));
        }
    }

    bool parkVehicle(Vehicle* vehicle, string entryGate) {
        for (int i = 0; i < floors.size(); i++) {
            int spotNum = floors[i].parkVehicle(vehicle);
            if (spotNum != -1) {
                cout << "Vehicle " << vehicle->getLicensePlate()
                     << " parked at Floor " << floors[i].getFloorId()
                     << ", Spot " << spotNum << endl;

                Ticket newTicket(vehicle->getLicensePlate(), vehicle->getVehicleType(), entryGate);
                activeTickets.insert({vehicle->getLicensePlate(), newTicket});
                cout << "Ticket generated for " << vehicle->getLicensePlate()
                     << " at Entry Gate " << entryGate << endl;
                return true;
            }
        }
        cout << "No spots available for " << vehicle->getVehicleType() << "!" << endl;
        return false;
    }

    bool unparkVehicle(string licensePlate, string exitGate) {
        for (int i = 0; i < floors.size(); i++) {
            int spotNum = floors[i].unparkVehicle(licensePlate);
            if (spotNum != -1) {
                cout << "Vehicle " << licensePlate
                     << " removed from Floor " << floors[i].getFloorId()
                     << ", Spot " << spotNum << endl;

                if (activeTickets.find(licensePlate) != activeTickets.end()) {
                    Ticket& t = activeTickets.at(licensePlate);
                    t.completeTicket(exitGate);

                    double hours = t.getDurationSeconds() / 3600.0;
                    if (hours < (1.0 / 60.0)) hours = 1.0 / 60.0;
                    double bill = hours * getRatePerHour(t.getVehicleType());

                    cout << "Entry Gate: " << t.getEntryGate() << " | Exit Gate: " << exitGate << endl;
                    cout << "Duration: " << (t.getDurationSeconds() / 60.0) << " minutes" << endl;
                    cout << "Bill: Rs. " << bill << endl;

                    processPayment(bill);

                    ticketHistory.push_back(t);
                    activeTickets.erase(licensePlate);
                }
                return true;
            }
        }
        cout << "Vehicle " << licensePlate << " not found!" << endl;
        return false;
    }

    void processPayment(double amount) {
        cout << "Payment of Rs. " << amount << " received. Thank you!" << endl;
    }

    void displayStatus() {
        for (int i = 0; i < floors.size(); i++) {
            floors[i].displayStatus();
        }
    }

    void displayHistory() {
        cout << "-- Parking History --" << endl;
        for (int i = 0; i < ticketHistory.size(); i++) {
            cout << "  " << ticketHistory[i].getLicensePlate()
                 << " [" << ticketHistory[i].getVehicleType() << "] : "
                 << "Gate " << ticketHistory[i].getEntryGate() << " -> " << ticketHistory[i].getExitGate()
                 << " | " << (ticketHistory[i].getDurationSeconds() / 60.0) << " minutes" << endl;
        }
    }
};

#endif