// LC 761 Special Binary String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string makeLargestSpecial(string s) {
        vector<string> parts;                      // the "mountains" s splits into
        int bal = 0, start = 0;
        for (int i = 0; i < (int)s.size(); i++) {
            bal += s[i] == '1' ? 1 : -1;
            if (bal == 0) {                        // s[start..i] is a mountain: 1 + inner + 0
                string inner = s.substr(start + 1, i - start - 1);
                parts.push_back("1" + makeLargestSpecial(inner) + "0");   // best inside first
                start = i + 1;
            }
        }
        sort(parts.begin(), parts.end(), greater<string>());   // biggest mountain first
        string res;
        for (auto &p : parts) res += p;
        return res;
    }
};
// ---- tests ----
bool special(const string& t) {
    int b = 0; for (char c : t) { b += c == '1' ? 1 : -1; if (b < 0) return false; }
    return b == 0 && !t.empty();
}
string brute(string s) {
    set<string> seen{s}; queue<string> q; q.push(s); string best = s;
    int n = s.size();
    while (!q.empty()) {
        string u = q.front(); q.pop(); best = max(best, u);
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) for (int k = j + 1; k <= n; k++) {
            string a = u.substr(i, j - i), b = u.substr(j, k - j);
            if (!special(a) || !special(b)) continue;
            string v = u.substr(0, i) + b + a + u.substr(k);
            if (seen.insert(v).second) q.push(v);
        }
    }
    return best;
}
int main() {
    bool ok = true;
    if (Solution().makeLargestSpecial("11011000") != "11100100") ok = false;
    if (Solution().makeLargestSpecial("10") != "10") ok = false;
    mt19937 rng(29);
    for (int it = 0; it < 300 && ok; it++) {
        int half = 1 + rng() % 6; string s; int open = 0, used = 0;   // random Dyck word
        while ((int)s.size() < 2 * half) {
            if (used < half && (open == 0 || rng() % 2)) { s += '1'; open++; used++; }
            else { s += '0'; open--; }
        }
        if (brute(s) != Solution().makeLargestSpecial(s)) { ok = false; cout << "mismatch " << s << "\n"; }
    }
    cout << (ok ? "OK 761" : "FAIL 761") << "\n";
}
