// LC 1449 Form Largest Integer With Digits That Add up to Target
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string largestNumber(vector<int>& cost, int target) {
        vector<int> dp(target + 1, INT_MIN);         // dp[t] = most digits with total cost exactly t
        dp[0] = 0;
        for (int t = 1; t <= target; t++)
            for (int d = 0; d < 9; d++)
                if (cost[d] <= t && dp[t - cost[d]] != INT_MIN)
                    dp[t] = max(dp[t], dp[t - cost[d]] + 1);
        if (dp[target] < 0) return "0";
        string res;
        int t = target;
        for (int d = 8; d >= 0; d--)                  // biggest digit first, as long as the length stays optimal
            while (cost[d] <= t && dp[t - cost[d]] == dp[t] - 1) {
                res += char('1' + d);
                t -= cost[d];
            }
        return res;
    }
};
// ---- tests ----
string brute(vector<int>& cost, int target) {   // DP over strings: compare by length, then lexicographically
    vector<string> best(target + 1, "#"); best[0] = "";
    auto better = [](const string& a, const string& b) { if (b == "#") return true; if (a.size() != b.size()) return a.size() > b.size(); return a > b; };
    for (int t = 1; t <= target; t++) for (int d = 0; d < 9; d++) if (cost[d] <= t && best[t - cost[d]] != "#") {
        string s = best[t - cost[d]] + char('1' + d); sort(s.rbegin(), s.rend());
        if (better(s, best[t])) best[t] = s;
    }
    return best[target] == "#" ? "0" : best[target];
}
int main() {
    Solution sol; bool ok = true;
    vector<int> a = {4,3,2,5,6,7,2,5,5}, b = {7,6,5,5,5,6,8,7,8}, c = {2,4,6,2,4,6,4,4,4};
    ok &= sol.largestNumber(a, 9) == "7772";
    ok &= sol.largestNumber(b, 12) == "85";
    ok &= sol.largestNumber(c, 5) == "0";
    mt19937 rng(17);
    for (int t = 0; t < 300 && ok; t++) {
        vector<int> cs(9); for (int& x : cs) x = rng() % 12 + 1; int tg = rng() % 30 + 1;
        if (sol.largestNumber(cs, tg) != brute(cs, tg)) ok = false;
    }
    puts(ok ? "OK 1449" : "FAIL 1449");
}
