// LC 260 Single Number III
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> singleNumber(vector<int>& nums) {
        unsigned x = 0;
        for (int v : nums) x ^= v;          // x = a ^ b (pairs cancel)
        unsigned low = x & (~x + 1);        // lowest bit where a and b differ (unsigned: safe for INT_MIN)
        int a = 0, b = 0;
        for (int v : nums) {
            if (v & low) a ^= v;            // split into two groups by that bit;
            else b ^= v;                    // each group has one single number
        }
        return {a, b};
    }
};
// ---- tests ----
bool same(vector<int> r, vector<int> e) { sort(r.begin(), r.end()); sort(e.begin(), e.end()); return r == e; }
int main() {
    bool ok = true;
    { vector<int> a{1,2,1,3,2,5}; ok &= same(Solution().singleNumber(a), {3,5}); }
    { vector<int> a{-1,0}; ok &= same(Solution().singleNumber(a), {-1,0}); }
    { vector<int> a{0,1}; ok &= same(Solution().singleNumber(a), {1,0}); }
    { vector<int> a{INT_MIN,INT_MAX}; ok &= same(Solution().singleNumber(a), {INT_MIN,INT_MAX}); }
    mt19937 rng(19);
    for (int t = 0; t < 300 && ok; t++) {
        set<int> s; int m = rng() % 5; while ((int)s.size() < m + 2) s.insert((int)rng());
        vector<int> v(s.begin(), s.end()); vector<int> a{v[0], v[1]};
        for (int i = 2; i < (int)v.size(); i++) { a.push_back(v[i]); a.push_back(v[i]); }
        shuffle(a.begin(), a.end(), rng); ok &= same(Solution().singleNumber(a), {v[0], v[1]});
    }
    puts(ok ? "OK 260" : "FAIL 260");
}
