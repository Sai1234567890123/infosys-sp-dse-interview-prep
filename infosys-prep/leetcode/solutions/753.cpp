// LC 753 Cracking the Safe
#include <bits/stdc++.h>
using namespace std;
class Solution {
    unordered_set<string> used;                       // edges (n-digit codes) already used
    string ans;
    int k;
    void dfs(const string& node) {                    // node = last n-1 digits typed
        for (int d = 0; d < k; d++) {
            string code = node + char('0' + d);
            if (used.count(code)) continue;
            used.insert(code);
            dfs(code.substr(1));                      // move to the next (n-1)-digit state
            ans += char('0' + d);                     // Hierholzer: append edge after finishing
        }
    }
public:
    string crackSafe(int n, int k) {
        this->k = k;
        string start(n - 1, '0');
        dfs(start);
        return ans + start;                           // Eulerian circuit over all k^n codes + start state
    }
};
// ---- tests ----
bool valid(const string& s, int n, int k) {
    int total = 1; for (int i = 0; i < n; i++) total *= k;
    if ((int)s.size() != total + n - 1) return false;
    set<string> seen;
    for (size_t i = 0; i + n <= s.size(); i++) seen.insert(s.substr(i, n));
    for (char c : s) if (c < '0' || c >= '0' + k) return false;
    return (int)seen.size() == total;
}
int main() {
    bool ok = true;
    ok &= valid(Solution().crackSafe(1, 2), 1, 2);
    ok &= valid(Solution().crackSafe(2, 2), 2, 2);
    for (int n = 1; n <= 4; n++) for (int k = 1; k <= 10; k++) {
        int t = 1; for (int i = 0; i < n; i++) t *= k;
        if (t > 4096) continue;
        if (!valid(Solution().crackSafe(n, k), n, k)) { ok = false; cout << "bad " << n << " " << k << "\n"; }
    }
    cout << (ok ? "OK 753" : "FAIL 753") << "\n";
}
