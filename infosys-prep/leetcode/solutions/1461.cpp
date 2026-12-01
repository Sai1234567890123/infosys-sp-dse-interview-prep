// LC 1461 Check If a String Contains All Binary Codes of Size K
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool hasAllCodes(string s, int k) {
        int need = 1 << k, n = s.size();
        if (n - k + 1 < need) return false;     // not enough windows
        vector<char> seen(need, 0);
        int mask = need - 1, cur = 0, found = 0;
        for (int i = 0; i < n; i++) {
            cur = ((cur << 1) | (s[i] - '0')) & mask;   // rolling k-bit window value
            if (i >= k - 1 && !seen[cur]) { seen[cur] = 1; found++; }
        }
        return found == need;
    }
};
// ---- tests ----
bool brute(const string& s, int k) {
    set<string> st; for (int i = 0; i + k <= (int)s.size(); i++) st.insert(s.substr(i, k));
    return (int)st.size() == (1 << k);
}
int main() {
    bool ok = true;
    if (Solution().hasAllCodes("00110110", 2) != true) { ok = false; cout << "FAIL 1461 ex1\n"; }
    if (Solution().hasAllCodes("0110", 1) != true) { ok = false; cout << "FAIL 1461 ex2\n"; }
    if (Solution().hasAllCodes("0110", 2) != false) { ok = false; cout << "FAIL 1461 ex3\n"; }
    mt19937 rng(20);
    for (int t = 0; t < 300; t++) {
        int n = rng() % 20 + 1, k = rng() % 3 + 1; string s; for (int i = 0; i < n; i++) s += char('0' + rng() % 2);
        if (Solution().hasAllCodes(s, k) != brute(s, k)) { ok = false; cout << "FAIL 1461 brute\n"; break; }
    }
    if (ok) cout << "OK 1461\n";
}
