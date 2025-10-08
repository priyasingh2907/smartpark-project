#include "scheduler.hpp"
#include <iostream>
#include <algorithm>
#include <iomanip>
#include <queue>
#include <climits>
using namespace std;

// =================== Utility: print metrics =======================
void Scheduler::printMetrics(const vector<Vehicle>& v, const string& algo) {
    cout << "\n=== " << algo << " Results ===\n";
    cout << "ID\tArr\tDur\tStart\tFinish\tWait\tTurn\n";
    double total_wait = 0, total_turn = 0;
    for (auto &p : v) {
        int wait = p.start - p.arrival;
        int turn = p.finish - p.arrival;
        total_wait += wait;
        total_turn += turn;
        cout << p.id << "\t" << p.arrival << "\t" << p.duration << "\t"
             << p.start << "\t" << p.finish << "\t" << wait << "\t" << turn << "\n";
    }
    cout << fixed << setprecision(2);
    cout << "Avg Waiting Time = " << total_wait / v.size() << endl;
    cout << "Avg Turnaround Time = " << total_turn / v.size() << endl;
}

// =================== FCFS =======================
vector<Vehicle> Scheduler::simulateFCFS(vector<Vehicle> v) {
    sort(v.begin(), v.end(), [](auto &a, auto &b) {
        return a.arrival < b.arrival;
    });
    int t = 0;
    for (auto &p : v) {
        if (t < p.arrival) t = p.arrival;
        p.start = t;
        p.finish = t + p.duration;
        t = p.finish;
    }
    return v;
}

// =================== SJF (Non-Preemptive) =======================
vector<Vehicle> Scheduler::simulateSJF(vector<Vehicle> v) {
    int n = v.size();
    vector<bool> done(n, false);
    int t = 0, completed = 0;
    while (completed < n) {
        int idx = -1;
        int minBurst = INT_MAX;
        for (int i = 0; i < n; i++) {
            if (!done[i] && v[i].arrival <= t && v[i].duration < minBurst) {
                minBurst = v[i].duration;
                idx = i;
            }
        }
        if (idx == -1) {
            t++;
            continue;
        }
        v[idx].start = t;
        v[idx].finish = t + v[idx].duration;
        t = v[idx].finish;
        done[idx] = true;
        completed++;
    }
    return v;
}

// =================== Priority (Non-Preemptive) =======================
vector<Vehicle> Scheduler::simulatePriority(vector<Vehicle> v) {
    int n = v.size();
    vector<bool> done(n, false);
    int t = 0, completed = 0;
    while (completed < n) {
        int idx = -1;
        int bestPriority = INT_MAX;
        for (int i = 0; i < n; i++) {
            if (!done[i] && v[i].arrival <= t && v[i].priority < bestPriority) {
                bestPriority = v[i].priority;
                idx = i;
            }
        }
        if (idx == -1) {
            t++;
            continue;
        }
        v[idx].start = t;
        v[idx].finish = t + v[idx].duration;
        t = v[idx].finish;
        done[idx] = true;
        completed++;
    }
    return v;
}

// =================== Round Robin =======================
vector<Vehicle> Scheduler::simulateRR(vector<Vehicle> v, int quantum) {
    int n = v.size();
    queue<int> q;
    vector<int> rem(n), start(n, -1);
    for (int i = 0; i < n; i++) rem[i] = v[i].duration;

    int t = 0, completed = 0;
    vector<bool> inQ(n, false);
    while (completed < n) {
        // enqueue newly arrived vehicles
        for (int i = 0; i < n; i++) {
            if (v[i].arrival <= t && rem[i] > 0 && !inQ[i]) {
                q.push(i);
                inQ[i] = true;
            }
        }
        if (q.empty()) {
            t++;
            continue;
        }

        int idx = q.front(); q.pop(); inQ[idx] = false;
        if (start[idx] == -1) start[idx] = t;
        int timeSlice = min(quantum, rem[idx]);
        t += timeSlice;
        rem[idx] -= timeSlice;

        // enqueue new arrivals during execution
        for (int i = 0; i < n; i++) {
            if (v[i].arrival <= t && rem[i] > 0 && !inQ[i]) {
                q.push(i);
                inQ[i] = true;
            }
        }

        if (rem[idx] == 0) {
            v[idx].start = start[idx];
            v[idx].finish = t;
            completed++;
        } else {
            q.push(idx);
            inQ[idx] = true;
        }
    }
    return v;
}

