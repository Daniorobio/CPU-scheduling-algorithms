#include "scheduler_common.hpp"

RunResult simulate_fcfs(const Instance& ins) {
    const int n = ins.n();
    vector<int> BT = ins.BT;
    vector<int> CT(n,0), TAT(n,0), WT(n,0), RTstart(n,-1);
    auto order = build_order(ins);

    queue<int> ready;
    auto updWT = [&](queue<int> q){
        while(!q.empty()){ WT[q.front()]++; q.pop(); }
    };

    int i = 0, time = 0, p = -1, done = 0;
    while (done < n) {
        while (i < n && order[i].first == time) { ready.push(order[i].second); i++; }
        if (p == -1 && ready.empty() && i < n && time < order[i].first) { time = order[i].first; continue; }
        if (p == -1 && !ready.empty()) {
            p = ready.front(); ready.pop();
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
