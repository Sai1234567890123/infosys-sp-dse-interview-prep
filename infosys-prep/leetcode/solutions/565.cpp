// LC 565 Array Nesting
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int arrayNesting(vector<int>& nums) {
        int n = nums.size(), best = 0;
        vector<bool> seen(n, false);
        for (int i = 0; i < n; i++) {
            if (seen[i]) continue;          // this cycle was already measured
            int len = 0;
            for (int j = i; !seen[j]; j = nums[j]) { seen[j] = true; len++; }
            best = max(best, len);          // a permutation splits into disjoint cycles
        }
        return best;
    }
};
// ---- tests ----
int brute(vector<int>& a) {
    int best = 0;
    for (int k = 0; k < (int)a.size(); k++) {
        set<int> s; int x = a[k];
        while (!s.count(x)) { s.insert(x); x = a[x]; }
        best = max(best, (int)s.size());
    }
    return best;
}
int main() {
    bool ok = true;
    vector<pair<vector<int>, int>> ex = {{{5,4,0,3,1,6,2}, 4}, {{0,1,2}, 1}};
    for (auto& [a, e] : ex) { Solution s; if (s.arrayNesting(a) != e) { ok = false; cout << "FAIL 565 example\n"; } }
    mt19937 rng(565);
    for (int it = 0; it < 500 && ok; it++) {
        int n = rng() % 12 + 1; vector<int> a(n); iota(a.begin(), a.end(), 0); shuffle(a.begin(), a.end(), rng);
        Solution s; if (s.arrayNesting(a) != brute(a)) { ok = false; cout << "FAIL 565 brute\n"; }
    }
    if (ok) cout << "OK 565\n";
}
