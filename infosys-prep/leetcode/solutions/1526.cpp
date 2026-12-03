// LC 1526 Minimum Number of Increments on Subarrays to Form a Target Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minNumberOperations(vector<int>& target) {
        int ops = target[0];                          // first column needs target[0] layers started
        for (size_t i = 1; i < target.size(); i++)
            ops += max(0, target[i] - target[i - 1]); // only a rise needs new operations; a drop just ends some
        return ops;
    }
};
// ---- tests ----
int brute(vector<int> a) { // repeatedly peel off a maximal run of positive values
    int ops = 0;
    while (true) { size_t i = 0; while (i < a.size() && a[i] == 0) i++; if (i == a.size()) break;
        while (i < a.size() && a[i] > 0) a[i++]--;
        ops++;
    }
    return ops;
}
int main() {
    bool ok = true;
    vector<vector<int>> in = {{1,2,3,2,1},{3,1,1,2},{3,1,5,4,2}}; vector<int> out = {3,4,7};
    for (int i = 0; i < 3; i++) if (Solution().minNumberOperations(in[i]) != out[i]) { ok = false; cout << "FAIL 1526 ex" << i + 1 << "\n"; }
    mt19937 rng(9);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 8 + 1; vector<int> a(n); for (auto& x : a) x = rng() % 6 + 1;
        if (Solution().minNumberOperations(a) != brute(a)) { ok = false; cout << "FAIL 1526 brute\n"; }
    }
    if (ok) cout << "OK 1526\n";
}
