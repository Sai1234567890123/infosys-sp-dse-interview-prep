// LC 532 K-diff Pairs in an Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findPairs(vector<int>& nums, int k) {
        unordered_map<int, int> cnt;
        for (int x : nums) cnt[x]++;
        int ans = 0;
        for (auto &[x, c] : cnt) {
            if (k == 0) ans += (c >= 2);              // pair (x, x) needs two copies of x
            else ans += cnt.count(x + k) ? 1 : 0;     // count each unique pair once, from its smaller value
        }
        return ans;
    }
};
// ---- tests ----
int brute(vector<int> a, int k) {
    set<pair<int,int>> s;
    for (size_t i = 0; i < a.size(); i++) for (size_t j = 0; j < a.size(); j++)
        if (i != j && a[j] - a[i] == k) s.insert({a[i], a[j]});
    return s.size();
}
int main() {
    bool ok = true;
    { vector<int> a{3,1,4,1,5}; ok &= Solution().findPairs(a, 2) == 2; }
    { vector<int> a{1,2,3,4,5}; ok &= Solution().findPairs(a, 1) == 4; }
    { vector<int> a{1,3,1,5,4}; ok &= Solution().findPairs(a, 0) == 1; }
    mt19937 rng(532);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 10, k = rng() % 5; vector<int> a(n);
        for (auto &x : a) x = (int)(rng() % 11) - 5;
        if (Solution().findPairs(a, k) != brute(a, k)) { ok = false; cout << "FAIL 532 brute\n"; }
    }
    cout << (ok ? "OK 532" : "FAIL 532") << "\n";
}
