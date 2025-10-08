#ifndef SCHEDULER_HPP
#define SCHEDULER_HPP
#include <vector>
#include <string>

struct Vehicle {
    int id;
    int arrival;
    int duration;
    int priority;
    int start;
    int finish;
};

class Scheduler {
public:
    static std::vector<Vehicle> simulateFCFS(std::vector<Vehicle> v);
    static std::vector<Vehicle> simulateSJF(std::vector<Vehicle> v);
    static std::vector<Vehicle> simulatePriority(std::vector<Vehicle> v);
    static std::vector<Vehicle> simulateRR(std::vector<Vehicle> v, int quantum);
    static void printMetrics(const std::vector<Vehicle>& v, const std::string& algo);
};
std::vector<Vehicle> loadVehiclesFromDB(const std::string& dbPath);

#endif
