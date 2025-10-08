#include "scheduler.hpp"
#include <iostream>
using namespace std;

int main() {
    cout << "SmartPark Simulator (DB mode)..." << endl;

    string dbPath = "../data/smartpark.db";  // adjust if needed
    vector<Vehicle> vehicles = loadVehiclesFromDB(dbPath);

    if (vehicles.empty()) {
        cerr << "No vehicles found in database!" << endl;
        return 1;
    }

    cout << "Loaded " << vehicles.size() << " vehicles from DB.\n";

    auto fcfs = Scheduler::simulateFCFS(vehicles);
    Scheduler::printMetrics(fcfs, "FCFS");

    auto sjf = Scheduler::simulateSJF(vehicles);
    Scheduler::printMetrics(sjf, "SJF");

    auto prio = Scheduler::simulatePriority(vehicles);
    Scheduler::printMetrics(prio, "Priority");

    auto rr = Scheduler::simulateRR(vehicles, 2);
    Scheduler::printMetrics(rr, "Round Robin (q=2)");

    return 0;
}
