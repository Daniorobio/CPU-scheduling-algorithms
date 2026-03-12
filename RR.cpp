#include "scheduler_common.hpp"

RunResult simulate_rr(const Instance& ins, int quantum) {
    const int n = ins.n();
    vector<int> BT = ins.BT;
    vector<int> CT(n,0), TAT(n,0), WT(n,0), RTstart(n,-1);
    auto order = build_order(ins);

    list<int> ready;
    auto updWT = [&](list<int>& L, list<int>::iterator cur){
        for (auto it = L.begin(); it != L.end(); ++it) if (it != cur) WT[*it]++;
    };

    int i = 0, time = 0, done = 0;
    int p = -1, used = 0;
    auto it = ready.end();

    while (done < n) {
        while (i < n && order[i].first == time) { ready.push_back(order[i].second); i++; }
        if (p == -1 && ready.empty() && i < n && time < order[i].first) { time = order[i].first; continue; }

        if (it == ready.end() && !ready.empty()) it = ready.begin();

        if (p == -1 && !ready.empty()) {
            p = *it;
            if (RTstart[p] == -1) RTstart[p] = time;
        }

        if (p != -1) {
            BT[p]--; used++;
            updWT(ready, it);

            if (BT[p] == 0) {
                CT[p] = time + 1;
                TAT[p] = CT[p] - ins.AT[p];
                p = -1; used = 0; done++;
                it = ready.erase(it); 
            } else if (used == quantum) {
                used = 0; p = -1;
                ++it; 
            }
        }
        time++;
    }

    RunResult r{ins.labels, ins.AT, ins.BT, ins.Q, ins.P, CT, TAT, WT, RTstart};
    return r;
}
