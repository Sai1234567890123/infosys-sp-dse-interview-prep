// LC 1803 Count Pairs With XOR in a Range
#include <bits/stdc++.h>
using namespace std;
class Solution {
    static const int B = 15;                            // values < 2^15 = 32768
    vector<array<int,2>> ch; vector<int> cnt;           // binary trie with subtree counts
    void insert(int x) {
        int u = 0;
        for (int b = B - 1; b >= 0; b--) {
            int c = x >> b & 1;
            if (!ch[u][c]) { ch[u][c] = ch.size(); ch.push_back({0, 0}); cnt.push_back(0); }
            u = ch[u][c]; cnt[u]++;
        }
    }
    int countLess(int x, int lim) {                     // #inserted y with (x ^ y) < lim
        int u = 0, res = 0;
        for (int b = B - 1; b >= 0 && u >= 0; b--) {
            int xb = x >> b & 1, lb = lim >> b & 1;
            if (lb) {
                // XOR bit 0 here makes the result smaller than lim: count that whole subtree
                if (ch[u][xb]) res += cnt[ch[u][xb]];
                u = ch[u][xb ^ 1] ? ch[u][xb ^ 1] : -1;  // keep XOR bit equal to 1 = lim's bit
            } else {
                u = ch[u][xb] ? ch[u][xb] : -1;          // XOR bit must be 0 to stay <= lim
            }
        }
        return res;
    }
public:
    int countPairs(vector<int>& nums, int low, int high) {
        ch.assign(1, {0, 0}); cnt.assign(1, 0);
        int ans = 0;
        for (int x : nums) {                             // pairs (earlier y, current x)
            ans += countLess(x, high + 1) - countLess(x, low);   // low <= x^y <= high
            insert(x);
        }
        return ans;
    }
};
// ---- tests ----
int brute(vector<int> &a, int lo, int hi) {
    int c = 0; for (size_t i = 0; i < a.size(); i++) for (size_t j = i + 1; j < a.size(); j++) { int v = a[i] ^ a[j]; c += v >= lo && v <= hi; }
    return c;
}
int main() {
    bool ok = true;
    { vector<int> a{1,4,2,7}; ok &= Solution().countPairs(a, 2, 6) == 6; }
    { vector<int> a{9,8,4,2,1}; ok &= Solution().countPairs(a, 5, 14) == 8; }
    mt19937 rng(1803);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 15; vector<int> a(n); for (auto &x : a) x = 1 + rng() % 20000;
        int lo = 1 + rng() % 20000, hi = 1 + rng() % 20000; if (lo > hi) swap(lo, hi);
        if (rng() % 3 == 0) { for (auto &x : a) x = 1 + rng() % 16; lo = 1 + rng() % 16; hi = lo + rng() % 16; }
        if (Solution().countPairs(a, lo, hi) != brute(a, lo, hi)) { ok = false; cout << "FAIL 1803 brute\n"; }
    }
    cout << (ok ? "OK 1803" : "FAIL 1803") << "\n";
}
