// LC 2808 Minimum Seconds to Equalize a Circular Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumSeconds(vector<int>& nums) {
        int n = nums.size();
        unordered_map<int, vector<int>> where;          // value -> sorted positions
        for (int i = 0; i < n; i++) where[nums[i]].push_back(i);
        int best = INT_MAX;
        for (auto& [v, pos] : where) {
            // the largest circular gap between consecutive copies decides the time:
            // the copies spread from both ends, so a gap of d steps fills in d/2 seconds
            int maxGap = pos[0] + n - pos.back();       // wrap-around gap
            for (int i = 1; i < (int)pos.size(); i++) maxGap = max(maxGap, pos[i] - pos[i - 1]);
            best = min(best, maxGap / 2);
        }
        return best;
    }
};
// ---- tests ----
int brute(vector<int> a) {
    int n = a.size(); int best = INT_MAX;
    for (int v : a) { // simulate spreading of value v
        vector<bool> has(n); for (int i = 0; i < n; i++) has[i] = a[i] == v; int s = 0;
        while (count(has.begin(), has.end(), true) < n) { vector<bool> nh = has; for (int i = 0; i < n; i++) if (has[(i+1)%n] || has[(i-1+n)%n]) nh[i] = true; has = nh; s++; }
        best = min(best, s);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,1,2}; ok &= Solution().minimumSeconds(a) == 1; }
    { vector<int> a{2,1,3,3,2}; ok &= Solution().minimumSeconds(a) == 2; }
    { vector<int> a{5,5,5,5}; ok &= Solution().minimumSeconds(a) == 0; }
    mt19937 rng(12);
    for (int t = 0; t < 300 && ok; t++) { int n = 1 + rng() % 9; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 4; ok &= Solution().minimumSeconds(a) == brute(a); }
    puts(ok ? "OK 2808" : "FAIL 2808");
}
