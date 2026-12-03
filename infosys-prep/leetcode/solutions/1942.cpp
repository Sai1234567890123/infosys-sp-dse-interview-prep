// LC 1942 The Number of the Smallest Unoccupied Chair
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int smallestChair(vector<vector<int>>& times, int targetFriend) {
        int n = times.size();
        vector<int> order(n);
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int a, int b) { return times[a][0] < times[b][0]; });
        priority_queue<int, vector<int>, greater<int>> freeChairs;          // reused chairs, smallest first
        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> busy;  // (leave time, chair)
        int nextNew = 0;                                                    // chairs never used yet: nextNew, nextNew+1, ...
        for (int f : order) {
            int t = times[f][0];
            while (!busy.empty() && busy.top().first <= t) {               // free every chair whose owner left by time t
                freeChairs.push(busy.top().second);
                busy.pop();
            }
            int chair;
            if (!freeChairs.empty()) { chair = freeChairs.top(); freeChairs.pop(); }
            else chair = nextNew++;
            if (f == targetFriend) return chair;
            busy.push({times[f][1], chair});
        }
        return -1;
    }
};
// ---- tests ----
int brute(const vector<vector<int>>& times, int target) {
    int n = times.size(); vector<int> seat(n, -1); vector<int> occ(n + 1, -1);
    for (int t = 1; t <= 40; t++) {
        for (int i = 0; i < n; i++) if (times[i][1] == t) occ[seat[i]] = -1;   // leaves first
        for (int i = 0; i < n; i++) if (times[i][0] == t) {
            int c = 0; while (occ[c] != -1) c++;
            occ[c] = i; seat[i] = c;
        }
    }
    return seat[target];
}
int main() {
    bool ok = true;
    auto chk = [&](vector<vector<int>> t, int tf, int exp) {
        int got = Solution().smallestChair(t, tf);
        if (got != exp) { ok = false; cout << "FAIL 1942 got " << got << " exp " << exp << "\n"; }
    };
    chk({{1,4},{2,3},{4,6}}, 1, 1);
    chk({{3,10},{1,5},{2,6}}, 0, 2);
    mt19937 rng(31);
    for (int it = 0; it < 500; it++) {
        int n = 2 + rng() % 8;
        vector<int> arr(30); iota(arr.begin(), arr.end(), 1); shuffle(arr.begin(), arr.end(), rng);
        vector<vector<int>> t(n);
        for (int i = 0; i < n; i++) t[i] = {arr[i], arr[i] + 1 + (int)(rng() % 10)};
        int tf = rng() % n;
        chk(t, tf, brute(t, tf));
    }
    cout << (ok ? "OK 1942" : "FAIL 1942") << "\n";
}
