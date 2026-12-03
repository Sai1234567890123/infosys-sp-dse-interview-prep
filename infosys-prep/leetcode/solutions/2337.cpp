// LC 2337 Move Pieces to Obtain a String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool canChange(string start, string target) {
        int n = start.size(), i = 0, j = 0;
        while (true) {
            while (i < n && start[i] == '_') i++;        // next piece in start
            while (j < n && target[j] == '_') j++;       // next piece in target
            if (i == n || j == n) return i == n && j == n;   // both must run out together
            if (start[i] != target[j]) return false;     // pieces can't pass each other, order must match
            if (start[i] == 'L' && i < j) return false;  // L only moves left
            if (start[i] == 'R' && i > j) return false;  // R only moves right
            i++; j++;
        }
    }
};
// ---- tests ----
bool brute(const string& s, const string& t) {
    set<string> seen{s}; queue<string> q; q.push(s);
    while (!q.empty()) {
        string c = q.front(); q.pop(); if (c == t) return true;
        for (size_t i = 0; i < c.size(); i++) {
            string d = c;
            if (c[i] == 'L' && i > 0 && c[i-1] == '_') swap(d[i], d[i-1]);
            else if (c[i] == 'R' && i + 1 < c.size() && c[i+1] == '_') swap(d[i], d[i+1]);
            else continue;
            if (seen.insert(d).second) q.push(d);
        }
    }
    return false;
}
int main() {
    bool ok = true;
    ok &= Solution().canChange("_L__R__R_", "L______RR") == true;
    ok &= Solution().canChange("R_L_", "__LR") == false;
    ok &= Solution().canChange("_R", "R_") == false;
    if (!ok) cout << "FAIL 2337 example\n";
    mt19937 rng(23); const string ch = "LR__";
    for (int it = 0; it < 600 && ok; it++) {
        int n = 1 + rng() % 8; string s(n, '_'), t;
        for (auto &c : s) c = ch[rng() % 4];
        if (rng() % 2) { t = s; shuffle(t.begin(), t.end(), rng); }   // same multiset half the time
        else { t = string(n, '_'); for (auto &c : t) c = ch[rng() % 4]; }
        if (Solution().canChange(s, t) != brute(s, t)) { ok = false; cout << "FAIL 2337 brute\n"; }
    }
    if (ok) cout << "OK 2337\n";
}
