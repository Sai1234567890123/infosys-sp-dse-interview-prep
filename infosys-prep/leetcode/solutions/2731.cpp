// LC 2731 Movement of Robots
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int sumDistance(vector<int>& nums, string s, int d) {
        const long long MOD = 1e9 + 7;
        int n = nums.size();
        // Two robots bouncing off each other look exactly like two robots passing through.
        // Only the set of positions matters, so ignore collisions.
        vector<long long> pos(n);
        for (int i = 0; i < n; i++) pos[i] = (long long)nums[i] + (s[i] == 'R' ? d : -d);
        sort(pos.begin(), pos.end());
        long long ans = 0, prefix = 0;                 // prefix = sum of pos[0..i-1] (mod)
        for (int i = 0; i < n; i++) {
            long long p = ((pos[i] % MOD) + MOD) % MOD;
            ans = (ans + p * i - prefix) % MOD;        // pos[i] - pos[j] for all j < i
            ans = (ans + MOD) % MOD;
            prefix = (prefix + p) % MOD;
        }
        return (int)ans;
    }
};
// ---- tests ----
long long brute(vector<int> a, string s, int d) {   // real simulation with half steps (coordinates doubled)
    int n = a.size(); vector<long long> p(n); vector<int> dir(n);
    for (int i = 0; i < n; i++) { p[i] = 2LL * a[i]; dir[i] = s[i] == 'R' ? 1 : -1; }
    for (int t = 0; t < 2 * d; t++) {
        for (int i = 0; i < n; i++) p[i] += dir[i];
        map<long long, vector<int>> at; for (int i = 0; i < n; i++) at[p[i]].push_back(i);
        for (auto& [x, v] : at) if (v.size() == 2) { swap(dir[v[0]], dir[v[1]]); }
    }
    long long sum = 0; for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) sum += llabs(p[i] - p[j]) / 2;
    return sum % 1000000007;
}
int main() {
    bool ok = true;
    { vector<int> a{-2,0,2}; ok &= Solution().sumDistance(a, "RLL", 3) == 8; }
    { vector<int> a{1,0}; ok &= Solution().sumDistance(a, "RL", 2) == 5; }
    mt19937 rng(131);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 2 + rng() % 5; set<int> st; while ((int)st.size() < n) st.insert((int)(rng() % 21) - 10);
        vector<int> a(st.begin(), st.end()); shuffle(a.begin(), a.end(), rng);
        string s; for (int i = 0; i < n; i++) s += "LR"[rng() % 2];
        int d = rng() % 12;
        if (Solution().sumDistance(a, s, d) != brute(a, s, d)) ok = false;
    }
    { vector<int> a{-2000000000, 2000000000}; long long exp = (4000000000LL + 2000000000LL) % 1000000007;
      ok &= Solution().sumDistance(a, "LR", 1000000000) == exp; }
    cout << (ok ? "OK 2731" : "FAIL 2731") << "\n";
}
