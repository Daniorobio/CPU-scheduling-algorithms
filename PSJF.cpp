#include "scheduler_common.hpp"

struct PQMinByBT {
    bool operator()(const pair<int,int>& a, const pair<int,int>& b) const {
        if (a.first == b.first) return a.second > b.second;
        return a.first > b.first;
    }
};

RunResult simulate_psjf(const Instance& ins) {
    const int n = ins.n();
    vector<int> BT = ins.BT;
    vector<int> CT(n,0), TAT(n,0), WT(n,0), RTstart(n,-1);
    auto order = build_order(ins);

    priority_queue<pair<int,int>, vector<pair<int,int>>, PQMinByBT> ready;
    auto updWT = [&](auto q){
        while(!q.empty()){ WT[q.top().second]++; q.pop(); }
    };

    int i = 0, time = 0, p = -1, done = 0;
    while (done < n) {
        while (i < n && order[i].first == time) {
            int id = order[i].second;
            ready.push({BT[id], id});
            i++;
        }
        if (p == -1 && ready.empty() && i < n && time < order[i].first) { time = order[i].first; continue; }

        if (p != -1 && !ready.empty() && ready.top().first < BT[p]) {
            ready.push({BT[p], p});
            p = -1;
        }
        if (p == -1 && !ready.empty()) {
            p = ready.top().second; ready.pop();
            if (RTstart[p] == -1) RTstart[p] = time;
        }
        if (p != -1) {
            BT[p]--;
            if (BT[p] == 0) {
                CT[p] = time + 1;
                TAT[p] = CT[p] - ins.AT[p];
                p = -1; done++;
            }
            updWT(ready);
        }
        time++;
    }

    RunResult r{ins.labels, ins.AT, ins.BT, ins.Q, ins.P, CT, TAT, WT, RTstart};
    return r;
}
