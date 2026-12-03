// LC 1982 Find Array Given Subset Sums
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> recoverArray(int n, vector<int>& sums) {
        vector<int> cur = sums, ans;
        sort(cur.begin(), cur.end());
        while ((int)cur.size() > 1) {
            int d = cur[1] - cur[0];             // |some element| = gap between the two smallest sums
            vector<int> without, with;           // sums of subsets without / with that element
            vector<bool> used(cur.size(), false);
            int j = 0;
            for (int i = 0; i < (int)cur.size(); i++) {
                if (used[i]) continue;
                used[i] = true;
                without.push_back(cur[i]);       // smallest unused sum x pairs with x + d
                while (used[j] || cur[j] != cur[i] + d) j++;  // pointer only moves forward
                used[j] = true;
                with.push_back(cur[j]);
            }
            // the half that still contains the empty sum 0 is the smaller array
            if (binary_search(without.begin(), without.end(), 0)) {
                ans.push_back(d);                // element is +d, keep sums without it
                cur = without;
            } else {
                ans.push_back(-d);               // element is -d, "with" half is the real rest
                cur = with;
            }
        }
        return ans;
    }
};
// ---- tests ----
vector<int> allSums(const vector<int>& a) {
    int n = a.size(); vector<int> r;
    for (int m = 0; m < (1 << n); m++) { int s = 0; for (int i = 0; i < n; i++) if (m >> i & 1) s += a[i]; r.push_back(s); }
    sort(r.begin(), r.end()); return r;
}
bool valid(int n, vector<int> sums) {
    vector<int> s2 = sums; auto r = Solution().recoverArray(n, s2);
    if ((int)r.size() != n) return false;
    sort(sums.begin(), sums.end()); return allSums(r) == sums;
}
int main() {
    bool ok = true;
    ok &= valid(3, {-3,-2,-1,0,0,1,2,3});
    ok &= valid(2, {0,0,0,0});
    ok &= valid(4, {0,0,5,5,4,-1,4,9,9,-1,4,3,4,8,3,8});
    mt19937 rng(7);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 8; vector<int> a(n); for (auto &x : a) x = (int)(rng() % 11) - 5;
        auto s = allSums(a); shuffle(s.begin(), s.end(), rng);
        if (!valid(n, s)) { ok = false; cout << "FAIL 1982 random\n"; }
    }
    cout << (ok ? "OK 1982" : "FAIL 1982") << endl;
}
