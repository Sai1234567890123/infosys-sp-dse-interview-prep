// LC 650 2 Keys Keyboard
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minSteps(int n) {
        // building n as copy + (d-1) pastes multiplies the length by d for d steps,
        // so the answer is the sum of the prime factors of n
        int steps = 0;
        for (int d = 2; d * d <= n; d++)
            while (n % d == 0) { steps += d; n /= d; }
        if (n > 1) steps += n;                          // leftover prime factor
        return steps;
    }
};
// ---- tests ----
int bfs(int n) {   // state (len, clipboard)
    if (n == 1) return 0;
    map<pair<int,int>, int> dist; queue<pair<int,int>> q; q.push({1, 0}); dist[{1, 0}] = 0;
    while (!q.empty()) {
        auto [l, c] = q.front(); q.pop(); int d = dist[{l, c}];
        if (l == n) return d;
        vector<pair<int,int>> nx{{l, l}}; if (c && l + c <= n) nx.push_back({l + c, c});
        for (auto &s : nx) if (!dist.count(s)) { dist[s] = d + 1; q.push(s); }
    }
    return -1;
}
int main() {
    bool ok = true;
    ok &= Solution().minSteps(3) == 3;
    ok &= Solution().minSteps(1) == 0;
    for (int n = 1; n <= 200 && ok; n++) ok &= Solution().minSteps(n) == bfs(n);
    cout << (ok ? "OK 650" : "FAIL 650") << endl;
}
