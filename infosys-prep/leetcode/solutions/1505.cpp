// LC 1505 Minimum Possible Integer After at Most K Adjacent Swaps On Digits
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<int> bit;
    void add(int i) { for (i++; i < (int)bit.size(); i += i & -i) bit[i]++; }
    int sum(int i) { int s = 0; for (; i > 0; i -= i & -i) s += bit[i]; return s; }  // moved count in [0, i)
public:
    string minInteger(string num, int k) {
        int n = num.size();
        bit.assign(n + 1, 0);
        vector<queue<int>> pos(10);                      // unused positions of each digit, left to right
        for (int i = 0; i < n; i++) pos[num[i] - '0'].push(i);
        string ans;
        for (int step = 0; step < n; step++) {
            for (int d = 0; d <= 9; d++) {               // smallest digit we can afford to bring forward
                if (pos[d].empty()) continue;
                int p = pos[d].front();
                int cost = p - sum(p);                   // digits still in front of it
                if (cost <= k) {
                    k -= cost;
                    ans += char('0' + d);
                    pos[d].pop();
                    add(p);                              // mark as moved out
                    break;
                }
            }
        }
        return ans;
    }
};
// ---- tests ----
string brute(string s, int k) {   // BFS over all strings reachable with <= k adjacent swaps
    map<string,int> dist; queue<string> q; dist[s] = 0; q.push(s); string best = s;
    while (!q.empty()) { string u = q.front(); q.pop(); best = min(best, u); if (dist[u] == k) continue;
        for (size_t i = 0; i + 1 < u.size(); i++) { string v = u; swap(v[i], v[i + 1]); if (!dist.count(v)) { dist[v] = dist[u] + 1; q.push(v); } } }
    return best;
}
int main() {
    Solution sol; bool ok = true;
    ok &= sol.minInteger("4321", 4) == "1342";
    ok &= sol.minInteger("100", 1) == "010";
    ok &= sol.minInteger("36789", 1000) == "36789";
    mt19937 rng(1505);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 6 + 1, k = rng() % 10 + 1; string s; for (int i = 0; i < n; i++) s += '0' + rng() % 4;
        if (sol.minInteger(s, k) != brute(s, k)) { ok = false; cout << s << " " << k << "\n"; }
    }
    puts(ok ? "OK 1505" : "FAIL 1505");
}
