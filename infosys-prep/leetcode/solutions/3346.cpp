// LC 3346 Maximum Frequency of an Element After Performing Operations I
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxFrequency(vector<int>& nums, int k, int numOperations) {
        int mx = *max_element(nums.begin(), nums.end());
        int V = mx + k + 2;
        vector<int> cnt(V + 1, 0), pre(V + 2, 0);
        for (int x : nums) cnt[x]++;
        for (int v = 0; v <= V; v++) pre[v + 1] = pre[v] + cnt[v];   // pre[v] = #elements < v
        int best = 0;
        for (int t = 1; t <= mx + k; t++) {                 // candidate final value t
            int lo = max(1, t - k), hi = min(V, t + k);
            int reach = pre[hi + 1] - pre[lo];              // elements that can become t
            int have = (t <= V) ? cnt[t] : 0;               // already equal, need no operation
            best = max(best, min(reach, have + numOperations));
        }
        return best;
    }
};
// ---- tests ----
int brute(const vector<int>& a, int k, int ops) {
    int n = a.size(), best = 0;
    // each index: choice 0 = untouched, else delta = choice-1-k (operated)
    vector<int> ch(n, 0);
    while (true) {
        int used = 0; map<int,int> f;
        for (int i = 0; i < n; i++) { if (ch[i]) used++; f[a[i] + (ch[i] ? ch[i] - 1 - k : 0)]++; }
        if (used <= ops) for (auto &p : f) best = max(best, p.second);   // fewer ops: remaining ones can add 0
        int i = 0; while (i < n && ch[i] == 2 * k + 1) ch[i++] = 0;
        if (i == n) break;
        ch[i]++;
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{1,4,5}; ok &= Solution().maxFrequency(a, 1, 2) == 2; }
    { vector<int> a{5,11,20,20}; ok &= Solution().maxFrequency(a, 5, 1) == 2; }
    if (!ok) cout << "FAIL 3346 example\n";
    mt19937 rng(11);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 5, k = rng() % 3, ops = rng() % (n + 1); vector<int> a(n);
        for (auto &x : a) x = 1 + rng() % 8;
        if (Solution().maxFrequency(a, k, ops) != brute(a, k, ops)) { ok = false; cout << "FAIL 3346 brute\n"; }
    }
    if (ok) cout << "OK 3346\n";
}
