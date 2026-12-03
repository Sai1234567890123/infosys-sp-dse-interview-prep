// LC 2332 The Latest Time to Catch a Bus
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int latestTimeCatchTheBus(vector<int>& buses, vector<int>& passengers, int capacity) {
        sort(buses.begin(), buses.end());
        sort(passengers.begin(), passengers.end());
        int j = 0, cnt = 0;                                // j = next passenger in line
        for (int b : buses) {                              // simulate boarding without us
            cnt = 0;
            while (j < (int)passengers.size() && passengers[j] <= b && cnt < capacity) { j++; cnt++; }
        }
        // last bus has room -> we can arrive at its departure time; else we must beat its last passenger
        int ans = (cnt < capacity) ? buses.back() : passengers[j - 1];
        j--;                                               // last boarded passenger
        while (j >= 0 && passengers[j] == ans) { ans--; j--; }   // can't share a time with a passenger
        return ans;
    }
};
// ---- tests ----
bool catches(vector<int> buses, vector<int> p, int cap, int t) {
    sort(buses.begin(), buses.end()); p.push_back(t); sort(p.begin(), p.end());
    size_t j = 0;
    for (int b : buses) { int c = 0; while (j < p.size() && p[j] <= b && c < cap) { if (p[j] == t) return true; j++; c++; } }
    return false;
}
int brute(const vector<int>& buses, const vector<int>& p, int cap) {
    int mx = *max_element(buses.begin(), buses.end());
    for (int t = mx; t >= 1; t--) {
        if (find(p.begin(), p.end(), t) != p.end()) continue;
        if (catches(buses, p, cap, t)) return t;
    }
    return -1;
}
int main() {
    bool ok = true;
    { vector<int> b{10,20}, p{2,17,18,19}; ok &= Solution().latestTimeCatchTheBus(b, p, 2) == 16; }
    { vector<int> b{20,30,10}, p{19,13,26,4,25,11,21}; ok &= Solution().latestTimeCatchTheBus(b, p, 2) == 20; }
    if (!ok) cout << "FAIL 2332 example\n";
    mt19937 rng(71);
    for (int it = 0; it < 600 && ok; it++) {
        int n = 1 + rng() % 4, m = 1 + rng() % 8, cap = 1 + rng() % 3;
        vector<int> pool(19); iota(pool.begin(), pool.end(), 2); shuffle(pool.begin(), pool.end(), rng);
        vector<int> b(pool.begin(), pool.begin() + n);
        shuffle(pool.begin(), pool.end(), rng);
        vector<int> p(pool.begin(), pool.begin() + m);
        auto b2 = b, p2 = p;
        if (Solution().latestTimeCatchTheBus(b2, p2, cap) != brute(b, p, cap)) { ok = false; cout << "FAIL 2332 brute\n"; }
    }
    if (ok) cout << "OK 2332\n";
}
