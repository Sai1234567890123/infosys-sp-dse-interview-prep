// LC 957 Prison Cells After N Days
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<int> step(const vector<int>& c) {
        vector<int> d(8, 0);                       // end cells always become 0
        for (int i = 1; i < 7; i++) d[i] = (c[i - 1] == c[i + 1]) ? 1 : 0;   // occupied iff both neighbours equal
        return d;
    }
public:
    vector<int> prisonAfterNDays(vector<int>& cells, int n) {
        // only 2^8 states exist, so the sequence must repeat; find the cycle and skip it
        map<vector<int>, int> seenAt;              // state -> day it was seen
        vector<int> cur = cells;
        for (int day = 0; day < n; day++) {
            auto it = seenAt.find(cur);
            if (it != seenAt.end()) {
                int cycle = day - it->second;
                int left = (n - day) % cycle;     // remaining days after skipping whole cycles
                while (left--) cur = step(cur);
                return cur;
            }
            seenAt[cur] = day;
            cur = step(cur);
        }
        return cur;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](vector<int> c, int n, vector<int> want, const char* tag) {
        auto r = Solution().prisonAfterNDays(c, n);
        if (r != want) { ok = false; cout << "FAIL 957 " << tag << " n=" << n << "\n"; }
    };
    chk({0,1,0,1,1,0,0,1}, 7, {0,0,1,1,0,0,0,0}, "ex1");
    chk({1,0,0,1,0,0,1,0}, 1000000000, {0,0,1,1,1,1,1,0}, "ex2");
    mt19937 rng(139);
    for (int it = 0; it < 300 && ok; it++) {
        vector<int> c(8); for (auto& x : c) x = rng() % 2;
        int n = 1 + rng() % 300;
        vector<int> sim = c;                      // plain day-by-day simulation
        for (int d = 0; d < n; d++) { vector<int> t(8, 0); for (int i = 1; i < 7; i++) t[i] = sim[i - 1] == sim[i + 1]; sim = t; }
        chk(c, n, sim, "brute");
    }
    cout << (ok ? "OK 957" : "FAIL 957") << "\n";
}
