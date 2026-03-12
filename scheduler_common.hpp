#ifndef SCHEDULER_COMMON_HPP
#define SCHEDULER_COMMON_HPP

#include <bits/stdc++.h>
using namespace std;

struct Instance {
    vector<string> labels;
    vector<int> AT, BT, Q, P;
    int n() const { return (int)AT.size(); }
};

struct RunResult {
    vector<string> labels;
    vector<int> AT, BT0, Q, P;
    vector<int> CT, TAT, WT, RTstart;
};

inline vector<pair<int,int>> build_order(const Instance& ins) {
    vector<pair<int,int>> order;
    order.reserve(ins.n());
    for (int i = 0; i < ins.n(); ++i) order.push_back({ins.AT[i], i});
    sort(order.begin(), order.end(), [](auto &a, auto &b){
        if (a.first != b.first) return a.first < b.first;
        return a.second < b.second;
    });
    return order;
}

inline void print_table(const RunResult& r, const string& title) {
    cout << "\n=== " << title << " ===\n";
    cout << "P\tAT\tBT\tQ\tCT\tTAT\tWT\tRT\n";
    cout << "-------------------------------------------------------------\n";
    double sw=0, st=0, sr=0;
    for (int i = 0; i < (int)r.AT.size(); ++i) {
        int RT = (r.RTstart[i] == -1 ? 0 : r.RTstart[i] - r.AT[i]);
        cout << r.labels[i] << "\t"
             << r.AT[i]     << "\t"
             << r.BT0[i]    << "\t"
             << r.Q[i]      << "\t"
             << r.CT[i]     << "\t"
             << r.TAT[i]    << "\t"
             << r.WT[i]     << "\t"
             << RT          << "\n";
        sw += r.WT[i]; st += r.TAT[i]; sr += RT;
    }
    int n = (int)r.AT.size();
    cout << fixed << setprecision(2);
    cout << "Promedios -> WT: " << (sw/n) << "  TAT: " << (st/n) << "  RT: " << (sr/n) << "\n";
}

RunResult simulate_fcfs (const Instance& ins);
RunResult simulate_sjf  (const Instance& ins);
RunResult simulate_psjf (const Instance& ins);
RunResult simulate_rr   (const Instance& ins, int quantum);

#endif
