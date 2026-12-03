// LC 1963 Minimum Number of Swaps to Make the String Balanced
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minSwaps(string s) {
        int open = 0, unmatched = 0;            // open = '[' waiting for a match
        for (char ch : s) {
            if (ch == '[') open++;
            else if (open > 0) open--;          // ']' matches an earlier '['
            else unmatched++;                   // ']' with nothing to match
        }
        // What is left looks like "]]]...[[[" with u of each. One swap fixes two pairs: "]]][[[" -> "[]][[]".
        return (unmatched + 1) / 2;
    }
};
// ---- tests ----
int brute(const string& s) {
    auto bal = [](const string& t) { int b = 0; for (char c : t) { b += c == '[' ? 1 : -1; if (b < 0) return false; } return b == 0; };
    map<string, int> d; queue<string> q; d[s] = 0; q.push(s);
    while (!q.empty()) {
        string t = q.front(); q.pop();
        if (bal(t)) return d[t];
        for (size_t i = 0; i < t.size(); i++) for (size_t j = i + 1; j < t.size(); j++) if (t[i] != t[j]) {
            string u = t; swap(u[i], u[j]);
            if (!d.count(u)) { d[u] = d[t] + 1; q.push(u); }
        }
    }
    return -1;
}
int main() {
    bool ok = true;
    auto chk = [&](string s, int exp) {
        int got = Solution().minSwaps(s);
        if (got != exp) { ok = false; cout << "FAIL 1963 " << s << " got " << got << " exp " << exp << "\n"; }
    };
    chk("][][", 1); chk("]]][[[", 2); chk("[]", 0);
    mt19937 rng(151);
    for (int it = 0; it < 300; it++) {
        int h = 1 + rng() % 5; string s = string(h, '[') + string(h, ']');
        shuffle(s.begin(), s.end(), rng);
        chk(s, brute(s));
    }
    cout << (ok ? "OK 1963" : "FAIL 1963") << "\n";
}
