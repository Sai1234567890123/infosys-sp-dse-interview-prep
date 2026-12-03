// LC 2344 Minimum Deletions to Make Array Divisible
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minOperations(vector<int>& nums, vector<int>& numsDivide) {
        int g = 0;
        for (int x : numsDivide) g = gcd(g, x);   // x divides all of them  <=>  x divides their gcd
        sort(nums.begin(), nums.end());
        for (int i = 0; i < (int)nums.size(); i++)
            if (g % nums[i] == 0) return i;          // delete everything smaller than nums[i]
        return -1;
    }
};
// ---- tests ----
int brute(vector<int> a, vector<int>& d) {
    int best = INT_MAX;
    for (int v : a) {
        bool f = true; for (int x : d) if (x % v) f = false;
        if (!f) continue;
        int del = 0; for (int y : a) if (y < v) del++;
        best = min(best, del);
    }
    return best == INT_MAX ? -1 : best;
}
int main() {
    bool ok = true;
    { Solution s; vector<int> a = {2,3,2,4,3}, d = {9,6,9,3,15}; if (s.minOperations(a, d) != 2) { ok = false; cout << "FAIL 2344 ex1\n"; } }
    { Solution s; vector<int> a = {4,3,6}, d = {8,2,6,10}; if (s.minOperations(a, d) != -1) { ok = false; cout << "FAIL 2344 ex2\n"; } }
    mt19937 rng(2344);
    for (int it = 0; it < 500 && ok; it++) {
        int n = rng() % 8 + 1, m = rng() % 5 + 1; vector<int> a(n), d(m);
        for (int& x : a) x = rng() % 12 + 1;
        int base = rng() % 6 + 1;
        for (int& x : d) x = base * (rng() % 6 + 1);
        auto e = brute(a, d); Solution s;
        if (s.minOperations(a, d) != e) { ok = false; cout << "FAIL 2344 brute\n"; }
    }
    if (ok) cout << "OK 2344\n";
}
