// LC 128 Longest Consecutive Sequence
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int longestConsecutive(vector<int>& nums) {
        unordered_set<int> s(nums.begin(), nums.end());
        int best = 0;
        for (int x : s) {
            if (s.count(x - 1)) continue;           // x is not the start of a run
            int len = 1;
            while (s.count(x + len)) len++;          // walk the run x, x+1, ...
            best = max(best, len);
        }
        return best;                                 // each number is visited O(1) times overall
    }
};
// ---- tests ----
int brute(vector<int> a) {
    sort(a.begin(), a.end()); a.erase(unique(a.begin(), a.end()), a.end());
    int best = 0, cur = 0;
    for (size_t i = 0; i < a.size(); i++) { cur = (i && a[i] == a[i-1] + 1) ? cur + 1 : 1; best = max(best, cur); }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{100,4,200,1,3,2}; ok &= Solution().longestConsecutive(a) == 4; }
    { vector<int> a{0,3,7,2,5,8,4,6,0,1}; ok &= Solution().longestConsecutive(a) == 9; }
    { vector<int> a{1,0,1,2}; ok &= Solution().longestConsecutive(a) == 3; }
    { vector<int> a{}; ok &= Solution().longestConsecutive(a) == 0; }
    mt19937 rng(7);
    for (int it = 0; it < 500 && ok; it++) {
        int n = rng() % 15; vector<int> a(n); for (auto &x : a) x = (int)(rng() % 31) - 15;
        if (Solution().longestConsecutive(a) != brute(a)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 128" : "FAIL 128") << "\n";
}
