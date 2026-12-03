// LC 3321 Find X-Sum of All K-Long Subarrays II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<long long> findXSum(vector<int>& nums, int k, int x) {
        unordered_map<int, int> cnt;
        set<pair<int, int>> top, rest;      // (frequency, value); top = the x "most frequent" pairs
        long long sum = 0;                  // sum of freq*value over top
        auto rebalance = [&]() {
            while ((int)top.size() < x && !rest.empty()) {          // fill top from the best of rest
                auto p = *rest.rbegin(); rest.erase(p); top.insert(p); sum += 1LL * p.first * p.second;
            }
            if (!rest.empty() && !top.empty() && *rest.rbegin() > *top.begin()) {   // one swap is enough per change
                auto a = *top.begin(), b = *rest.rbegin();
                top.erase(a); rest.erase(b); top.insert(b); rest.insert(a);
                sum += 1LL * b.first * b.second - 1LL * a.first * a.second;
            }
        };
        auto change = [&](int v, int d) {   // count of v changes by d
            pair<int, int> old{cnt[v], v};
            if (top.count(old)) { top.erase(old); sum -= 1LL * old.first * old.second; }
            else rest.erase(old);
            cnt[v] += d;
            if (cnt[v] > 0) rest.insert({cnt[v], v});
            rebalance();
        };
        vector<long long> ans;
        for (int i = 0; i < (int)nums.size(); i++) {
            change(nums[i], +1);
            if (i >= k) change(nums[i - k], -1);
            if (i >= k - 1) ans.push_back(sum);
        }
        return ans;
    }
};
// ---- tests ----
vector<long long> brute(vector<int>& a, int k, int x) {
    vector<long long> r;
    for (int i = 0; i + k <= (int)a.size(); i++) {
        map<int, int> c; for (int j = i; j < i + k; j++) c[a[j]]++;
        vector<pair<int, int>> v; for (auto &p : c) v.push_back({p.second, p.first});
        sort(v.rbegin(), v.rend()); long long s = 0;
        for (int t = 0; t < (int)v.size() && t < x; t++) s += 1LL * v[t].first * v[t].second;
        r.push_back(s);
    }
    return r;
}
int main() {
    bool ok = true;
    { vector<int> a{1,1,2,2,3,4,2,3}; ok &= Solution().findXSum(a, 6, 2) == vector<long long>({6,10,12}); }
    { vector<int> a{3,8,7,8,7,5}; ok &= Solution().findXSum(a, 2, 2) == vector<long long>({11,15,15,15,12}); }
    if (!ok) { cout << "FAIL 3321 examples\n"; return 0; }
    mt19937 rng(23);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 15; vector<int> a(n); for (auto &v : a) v = 1 + rng() % 6;
        int k = 1 + rng() % n, x = 1 + rng() % k;
        if (Solution().findXSum(a, k, x) != brute(a, k, x)) { cout << "FAIL 3321 brute\n"; return 0; }
    }
    cout << "OK 3321\n";
}
