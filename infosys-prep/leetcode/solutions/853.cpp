// LC 853 Car Fleet
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int carFleet(int target, vector<int>& position, vector<int>& speed) {
        int n = position.size();
        vector<int> idx(n);
        iota(idx.begin(), idx.end(), 0);
        sort(idx.begin(), idx.end(), [&](int a, int b) { return position[a] > position[b]; });   // closest to target first
        int fleets = 0;
        double slowest = -1;                       // arrival time of the fleet just ahead
        for (int i : idx) {
            double t = double(target - position[i]) / speed[i];   // arrival time if driving alone
            if (t > slowest) { fleets++; slowest = t; }           // cannot catch the fleet ahead: new fleet
            // else it catches up before (or at) the target and merges into that fleet
        }
        return fleets;
    }
};
// ---- tests ----
int brute(int target, vector<int>& pos, vector<int>& sp) {   // exact fractions, count distinct real arrival times
    int n = pos.size(); vector<int> id(n); iota(id.begin(), id.end(), 0);
    sort(id.begin(), id.end(), [&](int a, int b) { return pos[a] > pos[b]; });
    long long pn = -1, pd = 1; set<pair<long long,long long>> times;
    for (int i : id) {
        long long num = target - pos[i], den = sp[i];
        if (pn >= 0 && num * pd <= pn * den) { num = pn; den = pd; }   // blocked: arrives with the car ahead
        long long g = __gcd(num, den); times.insert({num / g, den / g}); pn = num; pd = den;
    }
    return times.size();
}
int main() {
    bool ok = true;
    { vector<int> p{10,8,0,5,3}, s{2,4,1,1,3}; ok &= Solution().carFleet(12, p, s) == 3; }
    { vector<int> p{3}, s{3}; ok &= Solution().carFleet(10, p, s) == 1; }
    { vector<int> p{0,2,4}, s{4,2,1}; ok &= Solution().carFleet(100, p, s) == 1; }
    mt19937 rng(61);
    for (int it = 0; it < 500 && ok; it++) {
        int target = 2 + rng() % 30, n = 1 + rng() % min(target, 8); vector<int> all(target); iota(all.begin(), all.end(), 0);
        shuffle(all.begin(), all.end(), rng); vector<int> p(all.begin(), all.begin() + n), s(n);
        for (auto& x : s) x = 1 + rng() % 6;
        if (Solution().carFleet(target, p, s) != brute(target, p, s)) ok = false;
    }
    cout << (ok ? "OK 853" : "FAIL 853") << "\n";
}
