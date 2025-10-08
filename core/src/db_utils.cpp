#include "scheduler.hpp"
#include <sqlite3.h>
#include <iostream>
#include <vector>
using namespace std;

vector<Vehicle> loadVehiclesFromDB(const string& dbPath) {
    sqlite3* db;
    vector<Vehicle> vehicles;

    if (sqlite3_open(dbPath.c_str(), &db)) {
        cerr << "Cannot open DB: " << sqlite3_errmsg(db) << endl;
        return vehicles;
    }

    const char* query = "SELECT vehicle_id, arrival_time, expected_duration, priority FROM vehicles;";
    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(db, query, -1, &stmt, nullptr) != SQLITE_OK) {
        cerr << "Query failed: " << sqlite3_errmsg(db) << endl;
        sqlite3_close(db);
        return vehicles;
    }

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        Vehicle v;
        v.id = sqlite3_column_int(stmt, 0);
        v.arrival = sqlite3_column_int(stmt, 1);
        v.duration = sqlite3_column_int(stmt, 2);
        v.priority = sqlite3_column_int(stmt, 3);
        vehicles.push_back(v);
    }

    sqlite3_finalize(stmt);
    sqlite3_close(db);

    return vehicles;
}
