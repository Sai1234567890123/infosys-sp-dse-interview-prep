// LC 2172 Maximum AND Sum of Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximumANDSum(vector<int>& nums, int numSlots) {
        int n = nums.size();
        vector<int> pw(numSlots + 1, 1);
        for (int i = 1; i <= numSlots; i++) pw[i] = pw[i - 1] * 3;
        // state = base-3 number, digit s = how many numbers already in slot s+1 (0, 1 or 2)
        vector<int> dp(pw[numSlots], -1);
        dp[0] = 0;
        int ans = 0;
        for (int st = 0; st < pw[numSlots]; st++) {
            if (dp[st] < 0) continue;
            int placed = 0;                                // numbers placed = sum of digits
            for (int s = 0, x = st; s < numSlots; s++, x /= 3) placed += x % 3;
            if (placed == n) { ans = max(ans, dp[st]); continue; }
            int v = nums[placed];                          // place the next number in order
            for (int s = 0; s < numSlots; s++) {
                if (st / pw[s] % 3 == 2) continue;         // slot full
                int ns = st + pw[s];
                dp[ns] = max(dp[ns], dp[st] + (v & (s + 1)));
            }
        }
        return ans;
    }
};
// ---- tests ----
int brute(vector<int>& a, int ns, int i, vector<int>& cnt) {
    if (i == (int)a.size()) return 0;
    int best = INT_MIN;
    for (int s = 1; s <= ns; s++) if (cnt[s] < 2) { cnt[s]++; best = max(best, (a[i] & s) + brute(a, ns, i + 1, cnt)); cnt[s]--; }
    return best;
}
int main() {
    bool ok = true;
    vector<vector<int>> in = {{1,2,3,4,5,6},{1,3,10,4,7,1}}; vector<int> sl = {3,9}, out = {9,24};
    for (int i = 0; i < 2; i++) if (Solution().maximumANDSum(in[i], sl[i]) != out[i]) { ok = false; cout << "FAIL 2172 ex" << i + 1 << "\n"; }
    mt19937 rng(2172);
    for (int it = 0; it < 300 && ok; it++) {
        int ns = rng() % 4 + 1, n = rng() % (2 * ns) + 1; vector<int> a(n); for (auto& x : a) x = rng() % 15 + 1;
        vector<int> cnt(ns + 1, 0);
        if (Solution().maximumANDSum(a, ns) != brute(a, ns, 0, cnt)) { ok = false; cout << "FAIL 2172 brute\n"; }
    }
    if (ok) cout << "OK 2172\n";
}
