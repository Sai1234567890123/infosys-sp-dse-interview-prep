// LC 898 Bitwise ORs of Subarrays
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int subarrayBitwiseORs(vector<int>& arr) {
        unordered_set<int> all;
        vector<int> cur;   // distinct ORs of subarrays ending at the current index
        for (int x : arr) {
            // extending every subarray by x; OR values only gain bits, so there are at most ~31 distinct ones
            vector<int> nxt = {x};
            for (int v : cur) {
                int w = v | x;
                if (w != nxt.back()) nxt.push_back(w);   // cur is ordered by start, so equal values are adjacent
            }
            cur.swap(nxt);
            all.insert(cur.begin(), cur.end());
        }
        return all.size();
    }
};
// ---- tests ----
int brute(vector<int>& a) {
    set<int> s;
    for (size_t i = 0; i < a.size(); i++) { int v = 0; for (size_t j = i; j < a.size(); j++) { v |= a[j]; s.insert(v); } }
    return s.size();
}
int main() {
    bool ok = true;
    vector<vector<int>> in = {{0},{1,1,2},{1,2,4}}; vector<int> out = {1, 3, 6};
    for (int i = 0; i < 3; i++) if (Solution().subarrayBitwiseORs(in[i]) != out[i]) { ok = false; cout << "FAIL 898 ex" << i + 1 << "\n"; }
    mt19937 rng(38);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 20 + 1; vector<int> a(n); int bits = rng() % 10 + 1; for (auto& x : a) x = rng() % (1 << bits);
        if (Solution().subarrayBitwiseORs(a) != brute(a)) { ok = false; cout << "FAIL 898 brute\n"; }
    }
    if (ok) cout << "OK 898\n";
}
