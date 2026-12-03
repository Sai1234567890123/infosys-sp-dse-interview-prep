// LC 2709 Greatest Common Divisor Traversal
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<int> p;
    int find(int x) { while (p[x] != x) x = p[x] = p[p[x]]; return x; }
public:
    bool canTraverseAllPairs(vector<int>& nums) {
        int n = nums.size();
        if (n == 1) return true;
        int mx = *max_element(nums.begin(), nums.end());
        vector<int> spf(mx + 1, 0);                   // smallest prime factor sieve
        for (int i = 2; i <= mx; i++)
            if (spf[i] == 0) for (int j = i; j <= mx; j += i) if (spf[j] == 0) spf[j] = i;
        p.resize(n);
        iota(p.begin(), p.end(), 0);
        vector<int> owner(mx + 1, -1);                // owner[prime] = first index whose number has this prime
        int comps = n;
        for (int i = 0; i < n; i++) {
            if (nums[i] == 1) return false;           // 1 shares no factor with anything
            for (int x = nums[i]; x > 1; ) {
                int pr = spf[x];
                while (x % pr == 0) x /= pr;
                if (owner[pr] == -1) owner[pr] = i;
                else {                                // same prime -> gcd > 1 -> same component
                    int a = find(i), b = find(owner[pr]);
                    if (a != b) { p[a] = b; comps--; }
                }
            }
        }
        return comps == 1;
    }
};
// ---- tests ----
bool brute(vector<int>& a) {
    int n = a.size(); vector<bool> vis(n, false); vector<int> st = {0}; vis[0] = true; int cnt = 1;
    while (!st.empty()) { int u = st.back(); st.pop_back();
        for (int v = 0; v < n; v++) if (!vis[v] && gcd(a[u], a[v]) > 1) { vis[v] = true; cnt++; st.push_back(v); } }
    return cnt == n;
}
int main() {
    bool good = true;
    auto check = [&](vector<int> v, bool exp) {
        bool got = Solution().canTraverseAllPairs(v);
        if (got != exp) { good = false; printf("FAIL 2709 got %d exp %d\n", got, exp); }
    };
    check({2,3,6}, true);
    check({3,9,5}, false);
    check({4,3,12,8}, true);
    check({1}, true);
    check({1,1}, false);
    mt19937 rng(48);
    for (int t = 0; t < 400 && good; t++) {
        int n = 1 + rng() % 8; vector<int> v(n);
        for (auto& x : v) x = 1 + rng() % 40;
        check(v, brute(v));
    }
    if (good) puts("OK 2709");
}
