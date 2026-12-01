// LC 649 Dota2 Senate
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string predictPartyVictory(string senate) {
        int n = senate.size();
        queue<int> r, d;                             // turn indices of active senators
        for (int i = 0; i < n; i++) (senate[i] == 'R' ? r : d).push(i);
        while (!r.empty() && !d.empty()) {
            int a = r.front(), b = d.front(); r.pop(); d.pop();
            // whoever acts first bans the next opponent and comes back next round
            if (a < b) r.push(a + n);
            else d.push(b + n);
        }
        return r.empty() ? "Dire" : "Radiant";
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    ok &= Solution().predictPartyVictory("RD") == "Radiant";
    ok &= Solution().predictPartyVictory("RDD") == "Dire";
    ok &= Solution().predictPartyVictory("DDRRR") == "Dire";
    cout << (ok ? "OK 649" : "FAIL 649") << "\n";
}
