#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
#include "scheduler_common.hpp"

using namespace std;

vector<int> BT, AT, Q, P, WT, CT, TAT, RT; 
vector<pair<int, int>> order;
int numProcesos;

bool compare_sort(const pair<int, int> &a, const pair<int, int> &b){
    bool ans;
    if(a.first == b.first)
        ans = a.second < b.second;
    else ans = a.first < b.first;
    return ans;
}

struct Compare{
    bool operator()(const pair<int, int> &a, const pair<int, int> &b) const {
        bool ans;
        if(a.first == b.first)
            ans = a.second > b.second;
        else ans = a.first > b.first;
        return ans;
    }
};

void check(priority_queue<pair<int,int>, vector<pair<int,int>>, Compare> &q, int &i, int time, int &p){
    while(i < numProcesos && time == order[i].first){
        if(p == -1){
            p = order[i].second;
            RT[p] = time;
        }
        else q.push({BT[order[i].second] ,order[i].second});
        i++;
    }
}

void uptadeWaitingTime(priority_queue<pair<int, int>, vector<pair<int, int>>, Compare> q){
    pair<int, int> p;
    while (!q.empty()) {
        p = q.top();
        q.pop();
        WT[p.second]++;
    }
}

void simulatingSJF(){
    priority_queue< pair<int,int>, vector<pair<int,int>>, Compare> ready;
    int p = -1, time = 0, terminados = 0, i = 0;
    while(terminados < numProcesos){
        check(ready, i, time, p);
        if(p == -1 && !ready.empty()){
            p = ready.top().second;
            ready.pop();
            RT[p] = time;
        }
        if(p != -1){
            BT[p]--;
            if(BT[p] == 0){
                CT[p] = time + 1;
                TAT[p] = CT[p] - AT[p];
                p = -1;
                terminados++;
            }
            uptadeWaitingTime(ready);
        }
        time++;
    }
}


RunResult simulate_sjf(const Instance& ins) {
    numProcesos = ins.n();
    AT = ins.AT;
    BT = ins.BT;
    Q  = ins.Q;
    P  = ins.P;

    WT.assign(numProcesos,0);
    CT.assign(numProcesos,0);
    TAT.assign(numProcesos,0);
    RT.assign(numProcesos,-1);

    order.clear();
    for(int i=0;i<numProcesos;i++){
        order.push_back({AT[i], i});
    }

    sort(order.begin(), order.end(), compare_sort);

    simulatingSJF();

    RunResult r{ins.labels, AT, ins.BT, Q, P, CT, TAT, WT, RT};
    return r;
}