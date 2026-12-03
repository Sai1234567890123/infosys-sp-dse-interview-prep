// LC 2835 Minimum Operations to Form Subsequence With Target Sum
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minOperations(vector<int>& nums, int target) {
        long long total = 0;
        vector<long long> cnt(32, 0);
        for (int x : nums) { total += x; cnt[__builtin_ctz(x)]++; }
        if (total < target) return -1;                 // splitting never changes the total
        int ops = 0;
        for (int i = 0; i < 31; i++) {
            if (target >> i & 1) {
                if (cnt[i] > 0) cnt[i]--;              // use an existing 2^i
                else {
                    int j = i + 1;
                    while (cnt[j] == 0) j++;           // smallest bigger power available
                    ops += j - i;                      // split 2^j down to 2^i
                    cnt[j]--;
                    for (int t = i; t < j; t++) cnt[t]++; // leftovers 2^i..2^(j-1); one extra 2^i used
                }
            }
            cnt[i + 1] += cnt[i] / 2;                  // unused small pieces combine upward for free
        }
        return ops;
    }
};
// ---- tests ----
// brute: BFS over multisets (order does not matter for a subsequence sum)
int brute(vector<int> a, int target) {
    auto can = [&](const vector<int>& v) {
        vector<char> r(target + 1, 0); r[0] = 1;
        for (int x : v) for (int s = target; s >= x; s--) r[s] |= r[s - x];
        return (bool)r[target];
    };
    sort(a.begin(), a.end());
    map<vector<int>, int> d; deque<vector<int>> q; d[a] = 0; q.push_back(a);
    while (!q.empty()) {
        auto v = q.front(); q.pop_front();
        if (can(v)) return d[v];
        for (size_t i = 0; i < v.size(); i++) if (v[i] > 1 && (i == 0 || v[i] != v[i-1])) {
            auto w = v; w.erase(w.begin() + i); w.push_back(v[i] / 2); w.push_back(v[i] / 2);
            sort(w.begin(), w.end());
            if (!d.count(w)) { d[w] = d[v] + 1; q.push_back(w); }
        }
    }
    return -1;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, int t, int e) { if (Solution().minOperations(a, t) != e) ok = false, cout << "FAIL 2835 ex\n"; };
    chk({1,2,8},7,1); chk({1,32,1,2},12,2); chk({1,32,1},35,-1);
    mt19937 rng(3);
    for (int tc = 0; tc < 300; tc++) {
        int n = rng() % 4 + 1; vector<int> a(n);
        for (auto& x : a) x = 1 << (rng() % 5);
        int t = rng() % 40 + 1;
        if (Solution().minOperations(a, t) != brute(a, t)) { ok = false; cout << "FAIL 2835 brute\n"; break; }
    }
    if (ok) cout << "OK 2835\n";
}
