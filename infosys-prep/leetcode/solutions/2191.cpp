// LC 2191 Sort the Jumbled Numbers
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> sortJumbled(vector<int>& mapping, vector<int>& nums) {
        int n = nums.size();
        vector<pair<long long, int>> v;             // (mapped value, original index)
        for (int i = 0; i < n; i++) {
            int x = nums[i];
            if (x == 0) { v.push_back({mapping[0], i}); continue; }   // 0 has one digit
            long long m = 0, p = 1;
            while (x) { m += mapping[x % 10] * p; p *= 10; x /= 10; }   // rebuild digit by digit
            v.push_back({m, i});
        }
        sort(v.begin(), v.end());                   // index as tie-break keeps the original order
        vector<int> res;
        for (auto& pr : v) res.push_back(nums[pr.second]);
        return res;
    }
};
// ---- tests ----
vector<int> brute(vector<int> mp, vector<int> nums) {
    vector<pair<long long, int>> v;
    for (int i = 0; i < (int)nums.size(); i++) { string s = to_string(nums[i]); for (auto& c : s) c = '0' + mp[c - '0']; v.push_back({stoll(s), i}); }
    stable_sort(v.begin(), v.end(), [](auto& a, auto& b) { return a.first < b.first; });
    vector<int> r; for (auto& p : v) r.push_back(nums[p.second]); return r;
}
int main() {
    bool ok = true;
    { vector<int> m{8,9,4,0,2,1,3,5,7,6}, a{991,338,38}; ok &= Solution().sortJumbled(m, a) == vector<int>({338,38,991}); }
    { vector<int> m{0,1,2,3,4,5,6,7,8,9}, a{789,456,123}; ok &= Solution().sortJumbled(m, a) == vector<int>({123,456,789}); }
    mt19937 rng(19);
    for (int it = 0; it < 400 && ok; it++) {
        vector<int> m(10); iota(m.begin(), m.end(), 0); shuffle(m.begin(), m.end(), rng);
        int n = 1 + rng() % 8; vector<int> a(n); for (auto& x : a) x = rng() % (rng() % 2 ? 1000 : 1000000000);
        if (Solution().sortJumbled(m, a) != brute(m, a)) ok = false;
    }
    cout << (ok ? "OK 2191" : "FAIL 2191") << "\n";
}
