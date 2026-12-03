// LC 1353 Maximum Number of Events That Can Be Attended
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxEvents(vector<vector<int>>& events) {
        sort(events.begin(), events.end());                 // by start day
        priority_queue<int, vector<int>, greater<int>> pq;  // end days of open events
        int n = events.size(), i = 0, attended = 0;
        int maxDay = 0;
        for (auto& e : events) maxDay = max(maxDay, e[1]);
        for (int day = 1; day <= maxDay; day++) {
            while (i < n && events[i][0] == day) pq.push(events[i++][1]);  // events that open today
            while (!pq.empty() && pq.top() < day) pq.pop();                // drop expired events
            if (!pq.empty()) { pq.pop(); attended++; }                     // attend the one ending soonest
        }
        return attended;
    }
};
// ---- tests ----
// brute: day by day, try attending each available event or skipping the day
int brute(vector<vector<int>>& ev, int day, int used, int maxDay) {
    if (day > maxDay) return 0;
    int best = brute(ev, day + 1, used, maxDay);
    for (int i = 0; i < (int)ev.size(); i++)
        if (!(used >> i & 1) && ev[i][0] <= day && day <= ev[i][1]) best = max(best, 1 + brute(ev, day + 1, used | (1 << i), maxDay));
    return best;
}
int main() {
    bool ok = true;
    vector<pair<vector<vector<int>>,int>> ex = {{{{1,2},{2,3},{3,4}},3},{{{1,2},{2,3},{3,4},{1,2}},4}};
    for (auto& [v, e] : ex) if (Solution().maxEvents(v) != e) { ok = false; printf("FAIL 1353 example\n"); }
    mt19937 rng(7);
    for (int it = 0; it < 300; it++) {
        int n = rng()%6+1; vector<vector<int>> ev(n);
        for (auto& e : ev) { int a = rng()%6+1, b = rng()%6+1; e = {min(a,b), max(a,b)}; }
        auto copy = ev;
        if (Solution().maxEvents(copy) != brute(ev, 1, 0, 6)) { ok = false; printf("FAIL 1353 brute\n"); break; }
    }
    if (ok) printf("OK 1353\n");
}
