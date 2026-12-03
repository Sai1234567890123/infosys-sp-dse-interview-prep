// LC 2532 Time to Cross a Bridge
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findCrossingTime(int n, int k, vector<vector<int>>& time) {
        // waiting queues: least efficient first = larger (left+right), then larger index
        typedef pair<int,int> P;
        priority_queue<P> waitL, waitR;
        priority_queue<P, vector<P>, greater<P>> workL, workR;   // (time when done, worker)
        for (int i = 0; i < k; i++) waitL.push({time[i][0] + time[i][2], i});
        int cur = 0;
        while (true) {
            while (!workL.empty() && workL.top().first <= cur) { int i = workL.top().second; workL.pop(); waitL.push({time[i][0] + time[i][2], i}); }
            while (!workR.empty() && workR.top().first <= cur) { int i = workR.top().second; workR.pop(); waitR.push({time[i][0] + time[i][2], i}); }
            if (!waitR.empty()) {                             // right side has priority
                int i = waitR.top().second; waitR.pop();
                cur += time[i][2];                            // cross right -> left with a box
                if (n == 0 && waitR.empty() && workR.empty()) return cur;   // last box arrived
                workL.push({cur + time[i][3], i});
            } else if (n > 0 && !waitL.empty()) {             // send someone for a box still unclaimed
                int i = waitL.top().second; waitL.pop();
                cur += time[i][0];
                n--;
                workR.push({cur + time[i][1], i});
            } else {                                          // bridge idle: jump to the next event
                int nxt = INT_MAX;
                if (!workR.empty()) nxt = min(nxt, workR.top().first);
                if (n > 0 && !workL.empty()) nxt = min(nxt, workL.top().first);
                cur = nxt;
            }
        }
    }
};
// ---- tests ----
// independent minute-by-minute simulation
int slow(int n, int k, vector<vector<int>> t) {
    vector<int> state(k, 0), until(k, 0);   // 0 wait left, 1 crossing to R, 2 picking, 3 wait right, 4 crossing to L, 5 putting
    int bridgeFree = 0, sent = 0, arrived = 0, last = 0;
    auto worse = [&](int a, int b) { int ea = t[a][0] + t[a][2], eb = t[b][0] + t[b][2]; return ea != eb ? ea > eb : a > b; };
    for (int now = 0; arrived < n; now++) {
        for (int i = 0; i < k; i++) if (until[i] == now) {
            if (state[i] == 1) { state[i] = 2; until[i] = now + t[i][1]; }
            if (state[i] == 4) { state[i] = 5; until[i] = now + t[i][3]; arrived++; last = now; }
        }
        for (int i = 0; i < k; i++) if (until[i] == now) {
            if (state[i] == 2) state[i] = 3;
            else if (state[i] == 5) state[i] = 0;
        }
        if (arrived >= n) break;
        if (bridgeFree <= now) {
            int pick = -1;
            for (int i = 0; i < k; i++) if (state[i] == 3 && (pick == -1 || worse(i, pick))) pick = i;
            if (pick != -1) { state[pick] = 4; until[pick] = now + t[pick][2]; bridgeFree = until[pick]; }
            else if (sent < n) {
                for (int i = 0; i < k; i++) if (state[i] == 0 && (pick == -1 || worse(i, pick))) pick = i;
                if (pick != -1) { state[pick] = 1; until[pick] = now + t[pick][0]; bridgeFree = until[pick]; sent++; }
            }
        }
    }
    return last;
}
int main() {
    bool ok = true;
    { vector<vector<int>> t{{1,1,2,1},{1,1,3,1},{1,1,4,1}}; ok &= Solution().findCrossingTime(1, 3, t) == 6; }
    { vector<vector<int>> t{{1,9,1,8},{10,10,10,10}}; ok &= Solution().findCrossingTime(3, 2, t) == 50; }
    mt19937 rng(2532);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 6, k = 1 + rng() % 4; vector<vector<int>> t(k, vector<int>(4));
        for (auto& r : t) for (auto& x : r) x = 1 + rng() % 5;
        if (Solution().findCrossingTime(n, k, t) != slow(n, k, t)) { ok = false; cout << "FAIL 2532 brute\n"; }
    }
    cout << (ok ? "OK 2532" : "FAIL 2532") << "\n";
}
