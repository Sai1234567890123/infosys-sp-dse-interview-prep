// LC 1481 Least Number of Unique Integers after K Removals
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findLeastNumOfUniqueInts(vector<int>& arr, int k) {
        unordered_map<int, int> freq;
        for (int x : arr) freq[x]++;
        vector<int> f;
        for (auto &[v, c] : freq) f.push_back(c);
        sort(f.begin(), f.end());                       // remove the rarest values first
        int left = f.size();
        for (int c : f) {
            if (k < c) break;                           // cannot wipe out this value completely
            k -= c; left--;
        }
        return left;
    }
};
// ---- tests ----
int brute(vector<int> a, int k) {   // try every subset of distinct values to delete fully
    map<int, int> f; for (int x : a) f[x]++; vector<int> c; for (auto &p : f) c.push_back(p.second);
    int m = c.size(), best = m;
    for (int s = 0; s < (1 << m); s++) { int tot = 0, cnt = 0; for (int i = 0; i < m; i++) if (s >> i & 1) { tot += c[i]; cnt++; } if (tot <= k) best = min(best, m - cnt); }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{5,5,4}; ok &= Solution().findLeastNumOfUniqueInts(a, 1) == 1; }
    { vector<int> a{4,3,1,1,3,3,2}; ok &= Solution().findLeastNumOfUniqueInts(a, 3) == 2; }
    mt19937 rng(1481);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 10, k = rng() % (n + 1); vector<int> a(n); for (auto &x : a) x = rng() % 5;
        vector<int> b = a;
        if (Solution().findLeastNumOfUniqueInts(a, k) != brute(b, k)) ok = false;
    }
    cout << (ok ? "OK 1481" : "FAIL 1481") << endl;
}
