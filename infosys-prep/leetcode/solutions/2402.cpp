// LC 2402 Meeting Rooms III
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int mostBooked(int n, vector<vector<int>>& meetings) {
        sort(meetings.begin(), meetings.end());                 // handle meetings by start time
        priority_queue<int, vector<int>, greater<int>> freeRooms;   // smallest free room number first
        for (int i = 0; i < n; i++) freeRooms.push(i);
        // busy rooms: (end time, room), earliest end first, then smaller room
        priority_queue<pair<long long,int>, vector<pair<long long,int>>, greater<>> busy;
        vector<int> cnt(n, 0);
        for (auto& m : meetings) {
            long long start = m[0], dur = m[1] - m[0];
            while (!busy.empty() && busy.top().first <= start) {      // release rooms that are done
                freeRooms.push(busy.top().second); busy.pop();
            }
            if (!freeRooms.empty()) {
                int r = freeRooms.top(); freeRooms.pop();
                busy.push({start + dur, r}); cnt[r]++;
            } else {
                auto [end, r] = busy.top(); busy.pop();               // wait for the first room to free up
                busy.push({end + dur, r}); cnt[r]++;                  // delayed meeting keeps its duration
            }
        }
        return max_element(cnt.begin(), cnt.end()) - cnt.begin();   // first maximum = lowest room number
    }
};
// ---- tests ----
int brute(int n, vector<vector<int>> m) {
    sort(m.begin(), m.end()); vector<long long> avail(n, 0); vector<int> cnt(n, 0);
    for (auto& x : m) {
        int pick = -1; for (int r = 0; r < n; r++) if (avail[r] <= x[0]) { pick = r; break; }
        long long st = x[0];
        if (pick < 0) { pick = 0; for (int r = 1; r < n; r++) if (avail[r] < avail[pick]) pick = r; st = avail[pick]; }
        avail[pick] = st + (x[1] - x[0]); cnt[pick]++;
    }
    return max_element(cnt.begin(), cnt.end()) - cnt.begin();
}
int main() {
    bool ok = true;
    { vector<vector<int>> m{{0,10},{1,5},{2,7},{3,4}}; ok &= Solution().mostBooked(2, m) == 0; }
    { vector<vector<int>> m{{1,20},{2,10},{3,5},{4,9},{6,8}}; ok &= Solution().mostBooked(3, m) == 1; }
    if (!ok) { cout << "FAIL 2402 examples\n"; return 0; }
    mt19937 rng(139);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 4, k = 1 + rng() % 10; set<int> starts; while ((int)starts.size() < k) starts.insert(rng() % 30);
        vector<vector<int>> m; for (int s : starts) m.push_back({s, s + 1 + (int)(rng() % 10)});
        shuffle(m.begin(), m.end(), rng);
        if (Solution().mostBooked(n, m) != brute(n, m)) { cout << "FAIL 2402 brute\n"; return 0; }
    }
    cout << "OK 2402\n";
}
