// LC 1585 Check If String Is Transformable With Substring Sort Operations
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool isTransformable(string s, string t) {
        vector<deque<int>> pos(10);              // unused positions of each digit in s, in order
        for (int i = 0; i < (int)s.size(); i++) pos[s[i] - '0'].push_back(i);
        for (char c : t) {
            int d = c - '0';
            if (pos[d].empty()) return false;     // digit counts differ
            int p = pos[d].front();               // t's next char must come from the first unused d
            // a smaller digit still sitting left of p can never be jumped over by d
            for (int e = 0; e < d; e++)
                if (!pos[e].empty() && pos[e].front() < p) return false;
            pos[d].pop_front();
        }
        return true;
    }
};
// ---- tests ----
bool brute(string s, string t) {
    set<string> seen{s};
    queue<string> q; q.push(s);
    while (!q.empty()) {
        string u = q.front(); q.pop();
        if (u == t) return true;
        int n = u.size();
        for (int i = 0; i < n; i++) for (int j = i + 2; j <= n; j++) {
            string v = u; sort(v.begin() + i, v.begin() + j);
            if (seen.insert(v).second) q.push(v);
        }
    }
    return false;
}
int main() {
    bool ok = true;
    auto chk = [&](string s, string t, bool want, const char* tag) {
        bool r = Solution().isTransformable(s, t);
        if (r != want) { ok = false; cout << "FAIL 1585 " << tag << "\n"; }
    };
    chk("84532", "34852", true, "ex1");
    chk("34521", "23415", true, "ex2");
    chk("12345", "12435", false, "ex3");
    mt19937 rng(5);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 6;
        string s(n, '0'), t;
        for (auto& c : s) c = '0' + rng() % 4;
        if (rng() % 3 == 0) { t = string(n, '0'); for (auto& c : t) c = '0' + rng() % 4; }
        else { t = s; shuffle(t.begin(), t.end(), rng); }
        bool b = brute(s, t);
        chk(s, t, b, "brute");
    }
    cout << (ok ? "OK 1585" : "FAIL 1585") << "\n";
}
