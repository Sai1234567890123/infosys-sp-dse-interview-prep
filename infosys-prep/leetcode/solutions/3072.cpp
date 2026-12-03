// LC 3072 Distribute Elements Into Two Arrays II
#include <bits/stdc++.h>
using namespace std;
class Solution {
    struct BIT {
        vector<int> t;
        BIT(int n) : t(n + 1, 0) {}
        void add(int i) { for (; i < (int)t.size(); i += i & -i) t[i]++; }
        int sum(int i) { int s = 0; for (; i > 0; i -= i & -i) s += t[i]; return s; }   // count of ranks <= i
    };
public:
    vector<int> resultArray(vector<int>& nums) {
        vector<int> vals(nums);                       // compress values to ranks 1..m
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());
        int m = vals.size();
        auto rk = [&](int x) { return int(lower_bound(vals.begin(), vals.end(), x) - vals.begin()) + 1; };
        BIT b1(m), b2(m);
        vector<int> a1 = {nums[0]}, a2 = {nums[1]};
        b1.add(rk(nums[0])); b2.add(rk(nums[1]));
        for (int i = 2; i < (int)nums.size(); i++) {
            int r = rk(nums[i]);
            int g1 = a1.size() - b1.sum(r), g2 = a2.size() - b2.sum(r);   // strictly greater counts
            bool to1 = g1 > g2 || (g1 == g2 && a1.size() <= a2.size());  // ties: shorter array, then arr1
            if (to1) { a1.push_back(nums[i]); b1.add(r); }
            else { a2.push_back(nums[i]); b2.add(r); }
        }
        a1.insert(a1.end(), a2.begin(), a2.end());
        return a1;
    }
};
// ---- tests ----
vector<int> brute(vector<int>& v) {
    vector<int> a = {v[0]}, b = {v[1]};
    for (size_t i = 2; i < v.size(); i++) { int g1 = 0, g2 = 0; for (int x : a) g1 += x > v[i]; for (int x : b) g2 += x > v[i];
        if (g1 > g2) a.push_back(v[i]); else if (g1 < g2) b.push_back(v[i]); else if (a.size() <= b.size()) a.push_back(v[i]); else b.push_back(v[i]); }
    a.insert(a.end(), b.begin(), b.end()); return a;
}
int main() {
    Solution sol; bool ok = true;
    vector<int> a = {2,1,3,3}, b = {5,14,3,1,2}, c = {3,3,3,3};
    ok &= sol.resultArray(a) == vector<int>({2,3,1,3});
    ok &= sol.resultArray(b) == vector<int>({5,3,1,2,14});
    ok &= sol.resultArray(c) == vector<int>({3,3,3,3});
    mt19937 rng(3072);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 12 + 3; vector<int> v(n); for (int& x : v) x = rng() % 8 + 1;
        if (sol.resultArray(v) != brute(v)) ok = false;
    }
    puts(ok ? "OK 3072" : "FAIL 3072");
}
