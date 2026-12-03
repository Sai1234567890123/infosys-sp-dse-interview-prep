// LC 752 Open the Lock
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int openLock(vector<string>& deadends, string target) {
        vector<int> dist(10000, -1);              // state = 4-digit number; -1 = unvisited
        vector<bool> dead(10000, false);
        for (auto& d : deadends) dead[stoi(d)] = true;
        int goal = stoi(target);
        if (dead[0]) return -1;                   // stuck before the first move
        queue<int> q; q.push(0); dist[0] = 0;
        int pw[4] = {1, 10, 100, 1000};
        while (!q.empty()) {                      // BFS: every move costs 1, first visit = fewest turns
            int s = q.front(); q.pop();
            if (s == goal) return dist[s];
            for (int p = 0; p < 4; p++) {
                int digit = s / pw[p] % 10;
                for (int delta : {1, 9}) {        // +1 or -1 (mod 10) on wheel p
                    int nd = (digit + delta) % 10;
                    int t = s + (nd - digit) * pw[p];
                    if (!dead[t] && dist[t] == -1) { dist[t] = dist[s] + 1; q.push(t); }
                }
            }
        }
        return -1;
    }
};
// ---- tests ----
int brute(const vector<string>& de, const string& tg) {
    set<string> dead(de.begin(), de.end()); if (dead.count("0000")) return -1;
    vector<int> D(10000, INT_MAX); D[0] = 0; bool ch = true;
    while (ch) { ch = false;
        for (int s = 0; s < 10000; s++) { char buf[5]; snprintf(buf, 5, "%04d", s); if (dead.count(buf) || D[s] == INT_MAX) continue;
            for (int p = 0; p < 4; p++) for (int dl : {1, -1}) { string t = buf; t[p] = char('0' + (t[p] - '0' + dl + 10) % 10); int ti = stoi(t);
                if (!dead.count(t) && D[s] + 1 < D[ti]) { D[ti] = D[s] + 1; ch = true; } } } }
    int g = stoi(tg); return D[g] == INT_MAX ? -1 : D[g];
}
int main() {
    bool ok = true;
    { vector<string> d{"0201","0101","0102","1212","2002"}; ok &= Solution().openLock(d, "0202") == 6; }
    { vector<string> d{"8888"}; ok &= Solution().openLock(d, "0009") == 1; }
    { vector<string> d{"8887","8889","8878","8898","8788","8988","7888","9888"}; ok &= Solution().openLock(d, "8888") == -1; }
    mt19937 rng(61);
    for (int it = 0; it < 40 && ok; it++) {
        int k = 1 + rng() % 4000; vector<string> d; char buf[5];
        for (int i = 0; i < k; i++) { snprintf(buf, 5, "%04d", (int)(rng() % 10000)); d.push_back(buf); }
        string tg; do { snprintf(buf, 5, "%04d", (int)(rng() % 10000)); tg = buf; } while (find(d.begin(), d.end(), tg) != d.end());
        if (Solution().openLock(d, tg) != brute(d, tg)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 752" : "FAIL 752") << "\n";
}
