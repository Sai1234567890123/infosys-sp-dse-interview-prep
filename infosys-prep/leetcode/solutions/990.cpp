// LC 990 Satisfiability of Equality Equations
#include <bits/stdc++.h>
using namespace std;
class Solution {
    int parent[26];
    int find(int x) { return parent[x] == x ? x : parent[x] = find(parent[x]); }  // path compression
public:
    bool equationsPossible(vector<string>& equations) {
        for (int i = 0; i < 26; i++) parent[i] = i;
        for (auto& e : equations)                      // pass 1: merge every "==" pair
            if (e[1] == '=') parent[find(e[0] - 'a')] = find(e[3] - 'a');
        for (auto& e : equations)                      // pass 2: a "!=" inside one group is a contradiction
            if (e[1] == '!' && find(e[0] - 'a') == find(e[3] - 'a')) return false;
        return true;
    }
};
// ---- tests ----
bool brute(const vector<string>& eq) {
    // 4 variables (a..d) never need more than 4 distinct values: try all 4^4 assignments.
    for (int m = 0; m < 256; m++) {
        int val[4]; for (int k = 0; k < 4; k++) val[k] = (m >> (2 * k)) & 3;
        bool good = true;
        for (auto& e : eq) {
            bool same = val[e[0] - 'a'] == val[e[3] - 'a'];
            if ((e[1] == '=') != same) { good = false; break; }
        }
        if (good) return true;
    }
    return false;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<string> v, bool exp) {
        bool got = Solution().equationsPossible(v);
        if (got != exp) { ok = false; cout << "FAIL 990\n"; }
    };
    chk({"a==b","b!=a"}, false);
    chk({"b==a","a==b"}, true);
    mt19937 rng(41);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 6; vector<string> v;
        for (int i = 0; i < n; i++) {
            string e = "a==a"; e[0] = char('a' + rng() % 4); e[3] = char('a' + rng() % 4);
            if (rng() % 3 == 0) e[1] = '!';
            v.push_back(e);
        }
        chk(v, brute(v));
    }
    cout << (ok ? "OK 990" : "FAIL 990") << "\n";
}
