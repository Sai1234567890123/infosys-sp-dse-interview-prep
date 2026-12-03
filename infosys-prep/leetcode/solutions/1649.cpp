// LC 1649 Create Sorted Array through Instructions
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int createSortedArray(vector<int>& instructions) {
        const int MOD = 1e9 + 7;
        int mx = *max_element(instructions.begin(), instructions.end());
        vector<int> bit(mx + 1, 0);                      // Fenwick tree: bit counts inserted values
        auto add = [&](int i) { for (; i <= mx; i += i & -i) bit[i]++; };
        auto sum = [&](int i) { int s = 0; for (; i > 0; i -= i & -i) s += bit[i]; return s; };   // count <= i
        long long cost = 0;
        for (int k = 0; k < (int)instructions.size(); k++) {
            int x = instructions[k];
            int less = sum(x - 1);                       // inserted values < x
            int greater = k - sum(x);                    // inserted values > x (k inserted so far)
            cost += min(less, greater);
            add(x);
        }
        return cost % MOD;
    }
};
// ---- tests ----
long long brute(const vector<int>& a) {
    long long c = 0;
    for (size_t k = 0; k < a.size(); k++) { int l = 0, g = 0; for (size_t j = 0; j < k; j++) { l += a[j] < a[k]; g += a[j] > a[k]; } c += min(l, g); }
    return c % 1000000007;
}
int main() {
    bool ok = true;
    vector<vector<int>> in = {{1,5,6,2},{1,2,3,6,5,4},{1,3,3,3,2,4,2,1,2}}; vector<int> out = {1,3,4};
    for (int i = 0; i < 3; i++) if (Solution().createSortedArray(in[i]) != out[i]) { ok = false; cout << "FAIL 1649 ex" << i + 1 << "\n"; }
    mt19937 rng(1649);
    for (int it = 0; it < 300 && ok; it++) {
        int n = rng() % 40 + 1, V = rng() % 20 + 1; vector<int> a(n); for (auto& x : a) x = rng() % V + 1;
        if (Solution().createSortedArray(a) != brute(a)) { ok = false; cout << "FAIL 1649 brute\n"; }
    }
    if (ok) cout << "OK 1649\n";
}
