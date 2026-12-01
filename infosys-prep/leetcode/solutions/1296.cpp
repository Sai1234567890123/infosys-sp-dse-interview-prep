// LC 1296 Divide Array in Sets of K Consecutive Numbers
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool isPossibleDivide(vector<int>& nums, int k) {
        if (nums.size() % k) return false;
        map<int, int> cnt;                          // sorted value -> count
        for (int x : nums) cnt[x]++;
        for (auto& [v, c] : cnt) {
            if (c == 0) continue;
            // the smallest remaining value must start c groups v, v+1, ..., v+k-1
            for (int d = 1; d < k; d++) {
                auto it = cnt.find(v + d);
                if (it == cnt.end() || it->second < c) return false;
                it->second -= c;
            }
        }
        return true;
    }
};
// ---- tests ----
bool brute2(vector<int> a, int k) {   // try every consecutive k-subset containing the smallest element
    if (a.empty()) return true;
    if ((int)a.size() < k) return false;
    sort(a.begin(), a.end());
    // choose any k-subset containing a[0] that is consecutive
    int n = a.size();
    for (int mask = 0; mask < (1 << n); mask++) {
        if (!(mask & 1) || __builtin_popcount(mask) != k) continue;
        vector<int> g, r; for (int i = 0; i < n; i++) (mask >> i & 1 ? g : r).push_back(a[i]);
        bool c = true; for (int i = 1; i < k; i++) if (g[i] != g[i - 1] + 1) c = false;
        if (c && brute2(r, k)) return true;
    }
    return false;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,3,3,4,4,5,6}; ok &= Solution().isPossibleDivide(a, 4) == true; }
    { vector<int> a{3,2,1,2,3,4,3,4,5,9,10,11}; ok &= Solution().isPossibleDivide(a, 3) == true; }
    { vector<int> a{1,2,3,4}; ok &= Solution().isPossibleDivide(a, 3) == false; }
    mt19937 rng(23);
    for (int it = 0; it < 400 && ok; it++) {
        int k = 1 + rng() % 3, n = k * (1 + rng() % 3) + (rng() % 4 == 0); vector<int> a(n);
        for (auto& x : a) x = 1 + rng() % 5;
        if (Solution().isPossibleDivide(a, k) != brute2(a, k)) ok = false;
    }
    cout << (ok ? "OK 1296" : "FAIL 1296") << "\n";
}
