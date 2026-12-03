// LC 899 Orderly Queue
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string orderlyQueue(string s, int k) {
        if (k >= 2) {                     // k>=2 lets us swap any adjacent pair -> any permutation
            sort(s.begin(), s.end());
            return s;
        }
        string best = s;                  // k==1: only rotations are reachable
        for (int i = 1; i < (int)s.size(); i++)
            best = min(best, s.substr(i) + s.substr(0, i));
        return best;
    }
};
// ---- tests ----
string brute(string s, int k) {
    set<string> seen{s}; queue<string> q; q.push(s); string best = s;
    while (!q.empty()) {
        string t = q.front(); q.pop(); best = min(best, t);
        for (int i = 0; i < k; i++) { string u = t.substr(0, i) + t.substr(i + 1) + t[i]; if (seen.insert(u).second) q.push(u); }
    }
    return best;
}
int main() {
    bool ok = true;
    ok &= Solution().orderlyQueue("cba", 1) == "acb";
    ok &= Solution().orderlyQueue("baaca", 3) == "aaabc";
    mt19937 rng(3);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 6, k = 1 + rng() % n; string s; for (int i = 0; i < n; i++) s += char('a' + rng() % 3);
        if (Solution().orderlyQueue(s, k) != brute(s, k)) { ok = false; cout << "mismatch " << s << " " << k << "\n"; }
    }
    cout << (ok ? "OK 899" : "FAIL 899") << "\n";
}
