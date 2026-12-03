// LC 777 Swap Adjacent in LR String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool canTransform(string start, string result) {
        // L only moves left through X, R only moves right through X, and L/R never pass each other.
        int n = start.size(), i = 0, j = 0;
        while (true) {
            while (i < n && start[i] == 'X') i++;     // next non-X in start
            while (j < n && result[j] == 'X') j++;    // next non-X in result
            if (i == n || j == n) return i == n && j == n;   // both must run out together
            if (start[i] != result[j]) return false;          // order of L/R must match
            if (start[i] == 'L' && i < j) return false;       // L cannot move right
            if (start[i] == 'R' && i > j) return false;       // R cannot move left
            i++; j++;
        }
    }
};
// ---- tests ----
bool brute(const string& s, const string& t) {
    set<string> seen{s}; queue<string> q; q.push(s);
    while (!q.empty()) {
        string u = q.front(); q.pop();
        if (u == t) return true;
        for (size_t i = 0; i + 1 < u.size(); i++) {
            string v = u;
            if (u[i] == 'X' && u[i + 1] == 'L') { v[i] = 'L'; v[i + 1] = 'X'; }
            else if (u[i] == 'R' && u[i + 1] == 'X') { v[i] = 'X'; v[i + 1] = 'R'; }
            else continue;
            if (seen.insert(v).second) q.push(v);
        }
    }
    return false;
}
int main() {
    bool ok = true;
    auto chk = [&](string s, string t, bool want, const char* tag) {
        bool r = Solution().canTransform(s, t);
        if (r != want) { ok = false; cout << "FAIL 777 " << tag << " " << s << " " << t << "\n"; }
    };
    chk("RXXLRXRXL", "XRLXXRRLX", true, "ex1");
    chk("X", "L", false, "ex2");
    mt19937 rng(101);
    const string C = "LRX";
    for (int it = 0; it < 800 && ok; it++) {
        int n = 1 + rng() % 8;
        string s(n, 'X'), t;
        for (auto& c : s) c = C[rng() % 3];
        if (rng() % 2) { t = s; shuffle(t.begin(), t.end(), rng); }
        else { t = string(n, 'X'); for (auto& c : t) c = C[rng() % 3]; }
        chk(s, t, brute(s, t), "brute");
    }
    cout << (ok ? "OK 777" : "FAIL 777") << "\n";
}
