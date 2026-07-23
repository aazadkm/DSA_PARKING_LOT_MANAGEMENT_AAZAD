#ifndef TICKET_H
#define TICKET_H

#include <string>
#include <ctime>
using namespace std;

class Ticket {
private:
    string licensePlate;
    string vehicleType;
    string entryGate;
    string exitGate;
    time_t entryTime;
    time_t exitTime;
    bool isComplete;

public:
    Ticket(string plate, string type, string entryGateName) {
        licensePlate = plate;
        vehicleType = type;
        entryGate = entryGateName;
        exitGate = "";
        entryTime = time(0);
        exitTime = 0;
        isComplete = false;
    }

    void completeTicket(string exitGateName) {
        exitGate = exitGateName;
        exitTime = time(0);
        isComplete = true;
    }

    string getLicensePlate() {
        return licensePlate;
    }

    string getVehicleType() {
        return vehicleType;
    }

    string getEntryGate() {
        return entryGate;
    }

    string getExitGate() {
        return exitGate;
    }

    time_t getEntryTime() {
        return entryTime;
    }

    time_t getExitTime() {
        return exitTime;
    }

    double getDurationSeconds() {
        if (!isComplete) return 0;
        return difftime(exitTime, entryTime);
    }
};

#endif