// LC 2002 Maximum Product of the Length of Two Palindromic Subsequences
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxProduct(string s) {
        int n = s.size();
        vector<pair<int,int>> pals;                    // (mask, length) of palindromic subsequences
        for (int mask = 1; mask < (1 << n); mask++) {
            string t;
            for (int i = 0; i < n; i++) if (mask >> i & 1) t += s[i];
            if (equal(t.begin(), t.begin() + t.size() / 2, t.rbegin())) pals.push_back({mask, (int)t.size()});
        }
        int best = 0;
        for (size_t i = 0; i < pals.size(); i++)
            for (size_t j = i + 1; j < pals.size(); j++)
                if (!(pals[i].first & pals[j].first))  // disjoint index sets
                    best = max(best, pals[i].second * pals[j].second);
        return best;
    }
};
// ---- tests ----
int main() {
    bool ok = true; Solution s;
    ok &= s.maxProduct("leetcodecom") == 9; ok &= s.maxProduct("bb") == 1; ok &= s.maxProduct("accbcaxxcxx") == 25;
    ok &= s.maxProduct("aaaaaaaaaaaa") == 36;
    cout << (ok ? "OK 2002" : "FAIL 2002") << endl;
}
