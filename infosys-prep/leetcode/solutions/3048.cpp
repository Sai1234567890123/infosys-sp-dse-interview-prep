// LC 3048 Earliest Second to Mark Indices I
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // can every index be marked using only the first t seconds?
    bool can(int t, vector<int>& nums, vector<int>& ci) {
        int n = nums.size();
        vector<int> last(n, -1);
        for (int s = 0; s < t; s++) last[ci[s] - 1] = s;   // mark each index as late as possible
        long long freeSec = 0;                // seconds available for decrements so far
        int marked = 0;
        for (int s = 0; s < t; s++) {
            int i = ci[s] - 1;
            if (last[i] == s) {               // deadline of index i: must be zero by now
                if (freeSec < nums[i]) return false;
                freeSec -= nums[i];
                marked++;
            } else freeSec++;                 // any other second can be spent decrementing
        }
        return marked == n;
    }
public:
    int earliestSecondToMarkIndices(vector<int>& nums, vector<int>& changeIndices) {
        int m = changeIndices.size();
        int lo = 1, hi = m, ans = -1;         // feasibility is monotone in t -> binary search
        while (lo <= hi) {
            int mid = (lo + hi) / 2;
            if (can(mid, nums, changeIndices)) { ans = mid; hi = mid - 1; }
            else lo = mid + 1;
        }
        return ans;
    }
};
// ---- tests ----
// brute: DFS over every choice each second (tiny inputs only)
int bruteBest;
void dfs(int s, vector<int>& v, vector<bool>& mk, int cnt, vector<int>& ci) {
    int n = v.size();
    if (cnt == n) { bruteBest = min(bruteBest, s); return; }
    if (s == (int)ci.size() || s >= bruteBest) return;
    dfs(s + 1, v, mk, cnt, ci);                               // do nothing
    int c = ci[s] - 1;
    if (!mk[c] && v[c] == 0) { mk[c] = true; dfs(s + 1, v, mk, cnt + 1, ci); mk[c] = false; }
    for (int i = 0; i < n; i++) if (v[i] > 0) { v[i]--; dfs(s + 1, v, mk, cnt, ci); v[i]++; }
}
int brute(vector<int> v, vector<int> ci) {
    bruteBest = INT_MAX; vector<bool> mk(v.size(), false);
    dfs(0, v, mk, 0, ci); return bruteBest == INT_MAX ? -1 : bruteBest;
}
int main() {
    bool ok = true;
    { vector<int> a{2,2,0}, c{2,2,2,2,3,2,2,1}; ok &= Solution().earliestSecondToMarkIndices(a, c) == 8; }
    { vector<int> a{1,3}, c{1,1,1,2,1,1,1}; ok &= Solution().earliestSecondToMarkIndices(a, c) == 6; }
    { vector<int> a{0,1}, c{2,2,2}; ok &= Solution().earliestSecondToMarkIndices(a, c) == -1; }
    mt19937 rng(5);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 3, m = 1 + rng() % 7;
        vector<int> a(n), c(m); for (auto &x : a) x = rng() % 3; for (auto &x : c) x = 1 + rng() % n;
        if (Solution().earliestSecondToMarkIndices(a, c) != brute(a, c)) { ok = false; cout << "FAIL 3048 random\n"; }
    }
    cout << (ok ? "OK 3048" : "FAIL 3048") << endl;
}
