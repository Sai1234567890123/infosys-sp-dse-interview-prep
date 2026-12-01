// LC 1687 Delivering Boxes from Storage to Ports
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int boxDelivering(vector<vector<int>>& boxes, int portsCount, int maxBoxes, int maxWeight) {
        int n = boxes.size();
        // ch[i]: port changes among the first i boxes; W[i]: weight of the first i boxes
        vector<long long> W(n + 1, 0);
        vector<int> ch(n + 1, 0), dp(n + 1, 0);
        for (int i = 1; i <= n; i++) {
            W[i] = W[i - 1] + boxes[i - 1][1];
            ch[i] = ch[i - 1] + (i >= 2 && boxes[i - 1][0] != boxes[i - 2][0]);
        }
        // trip carrying boxes j..i-1 costs 2 + (ch[i] - ch[j+1]) -> dp[i] = ch[i] + 2 + min(dp[j] - ch[j+1])
        auto g = [&](int j) { return dp[j] - ch[j + 1]; };
        deque<int> dq{0};                       // candidate j's with increasing g
        for (int i = 1; i <= n; i++) {
            while (i - dq.front() > maxBoxes || W[i] - W[dq.front()] > maxWeight) dq.pop_front();   // too many boxes / too heavy
            dp[i] = g(dq.front()) + ch[i] + 2;
            if (i < n) {
                while (!dq.empty() && g(dq.back()) >= g(i)) dq.pop_back();
                dq.push_back(i);
            }
        }
        return dp[n];
    }
};
// ---- tests ----
int brute(vector<vector<int>>& b, int mb, int mw) {
    int n = b.size(); vector<int> dp(n + 1, INT_MAX); dp[0] = 0;
    for (int i = 1; i <= n; i++) for (int j = i - 1; j >= 0 && i - j <= mb; j--) {
        int w = 0, t = 2; for (int x = j; x < i; x++) { w += b[x][1]; if (x > j && b[x][0] != b[x - 1][0]) t++; }
        if (w > mw) break;
        dp[i] = min(dp[i], dp[j] + t);
    }
    return dp[n];
}
int main() {
    bool ok = true;
    { vector<vector<int>> b{{1,1},{2,1},{1,1}}; ok &= Solution().boxDelivering(b, 2, 3, 3) == 4; }
    { vector<vector<int>> b{{1,2},{3,3},{3,1},{3,1},{2,4}}; ok &= Solution().boxDelivering(b, 3, 3, 6) == 6; }
    { vector<vector<int>> b{{1,4},{1,2},{2,1},{2,1},{3,2},{3,4}}; ok &= Solution().boxDelivering(b, 3, 6, 7) == 6; }
    mt19937 rng(1687);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 9, P = 1 + rng() % 3, mb = 1 + rng() % 4, mw = 1 + rng() % 8;
        vector<vector<int>> b(n); for (auto& v : b) v = {1 + (int)(rng() % P), 1 + (int)(rng() % mw)};
        if (Solution().boxDelivering(b, P, mb, mw) != brute(b, mb, mw)) { ok = false; cout << "FAIL 1687 brute\n"; }
    }
    cout << (ok ? "OK 1687" : "FAIL 1687") << "\n";
}
