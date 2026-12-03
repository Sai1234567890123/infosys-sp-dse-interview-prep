// LC 3049 Earliest Second to Mark Indices II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int earliestSecondToMarkIndices(vector<int>& nums, vector<int>& changeIndices) {
        int n = nums.size(), m = changeIndices.size();
        long long total = 0;
        for (int x : nums) total += x;
        vector<int> first(n, -1);                  // first second where index i can be set to 0
        for (int s = 0; s < m; s++)
            if (first[changeIndices[s] - 1] == -1) first[changeIndices[s] - 1] = s;
        // can every index be marked using only seconds 0..t-1 ?
        auto check = [&](int t) {
            long long freeSec = 0, savedSum = 0;   // free seconds; sum of values wiped by "set to 0"
            priority_queue<int, vector<int>, greater<int>> zeroed;  // values we chose to wipe
            for (int s = t - 1; s >= 0; s--) {     // scan backwards so later free seconds are known
                int i = changeIndices[s] - 1;
                if (nums[i] <= 1 || first[i] != s) { freeSec++; continue; }   // wiping is no gain
                zeroed.push(nums[i]); savedSum += nums[i];
                if (freeSec > 0) freeSec--;        // a later free second will mark i
                else {                             // no later second to mark it: drop the cheapest wipe
                    savedSum -= zeroed.top(); zeroed.pop();
                    freeSec++;                     // second s becomes free again
                }
            }
            // the rest must be decremented and marked one by one in the free seconds
            long long need = (total - savedSum) + (n - (long long)zeroed.size());
            return need <= freeSec;
        };
        int lo = n, hi = m, ans = -1;              // at least n seconds are needed for n marks
        while (lo <= hi) {                         // feasibility is monotone in t
            int mid = (lo + hi) / 2;
            if (check(mid)) { ans = mid; hi = mid - 1; } else lo = mid + 1;
        }
        return ans;
    }
};
// ---- tests ----
// brute: explore all reachable states second by second (setting to 0 is the only useful "set")
int brute(vector<int> nums, vector<int> ci) {
    int n = nums.size(), m = ci.size();
    set<pair<vector<int>, int>> cur{{nums, 0}};
    for (int s = 0; s < m; s++) {
        set<pair<vector<int>, int>> nxt;
        for (auto &[v, mk] : cur) {
            nxt.insert({v, mk});
            for (int i = 0; i < n; i++) if (v[i] > 0) { auto w = v; w[i]--; nxt.insert({w, mk}); }
            { auto w = v; w[ci[s] - 1] = 0; nxt.insert({w, mk}); }
            for (int i = 0; i < n; i++) if (v[i] == 0 && !(mk >> i & 1)) nxt.insert({v, mk | 1 << i});
        }
        cur = nxt;
        for (auto &st : cur) if (st.second == (1 << n) - 1) return s + 1;
    }
    return -1;
}
int main() {
    bool ok = true;
    { vector<int> a{3,2,3}, c{1,3,2,2,2,2,3}; if (Solution().earliestSecondToMarkIndices(a, c) != 6) ok = false; }
    { vector<int> a{0,0,1,2}, c{1,2,1,2,1,2,1,2}; if (Solution().earliestSecondToMarkIndices(a, c) != 7) ok = false; }
    { vector<int> a{1,2,3}, c{1,2,3}; if (Solution().earliestSecondToMarkIndices(a, c) != -1) ok = false; }
    mt19937 rng(23);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 3, m = 1 + rng() % 8;
        vector<int> a(n), c(m); for (auto &x : a) x = rng() % 4; for (auto &x : c) x = 1 + rng() % n;
        int e = brute(a, c), r = Solution().earliestSecondToMarkIndices(a, c);
        if (e != r) { ok = false; cout << "mismatch got " << r << " exp " << e << "\n"; }
    }
    cout << (ok ? "OK 3049" : "FAIL 3049") << "\n";
}
