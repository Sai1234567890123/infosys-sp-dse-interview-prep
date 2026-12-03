// LC 539 Minimum Time Difference
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findMinDifference(vector<string>& timePoints) {
        vector<int> mins;
        for (auto& t : timePoints) mins.push_back(stoi(t.substr(0, 2)) * 60 + stoi(t.substr(3, 2)));
        sort(mins.begin(), mins.end());
        int best = 1440 + mins[0] - mins.back();   // wrap around midnight: last -> first of next day
        for (int i = 1; i < (int)mins.size(); i++) best = min(best, mins[i] - mins[i - 1]);   // neighbours after sorting
        return best;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<string> t{"23:59","00:00"}; ok &= Solution().findMinDifference(t) == 1; }
    { vector<string> t{"00:00","23:59","00:00"}; ok &= Solution().findMinDifference(t) == 0; }
    mt19937 rng(27);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 2 + rng() % 8; vector<string> t; vector<int> v;
        for (int i = 0; i < n; i++) { int h = rng() % 24, m = rng() % 60; char buf[8]; snprintf(buf, sizeof buf, "%02d:%02d", h, m); t.push_back(buf); v.push_back(h * 60 + m); }
        int best = INT_MAX;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) { int d = abs(v[i] - v[j]); best = min(best, min(d, 1440 - d)); }
        if (Solution().findMinDifference(t) != best) ok = false;
    }
    cout << (ok ? "OK 539" : "FAIL 539") << "\n";
}
