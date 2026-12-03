// LC 2563 Count the Number of Fair Pairs
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // number of pairs i<j (in sorted order) with a[i] + a[j] <= limit
    long long countAtMost(const vector<int>& a, long long limit) {
        long long cnt = 0;
        int i = 0, j = (int)a.size() - 1;
        while (i < j) {
            if ((long long)a[i] + a[j] <= limit) { cnt += j - i; i++; }   // a[i] pairs with all of a[i+1..j]
            else j--;
        }
        return cnt;
    }
public:
    long long countFairPairs(vector<int>& nums, int lower, int upper) {
        sort(nums.begin(), nums.end());                 // pair count does not depend on order
        return countAtMost(nums, upper) - countAtMost(nums, (long long)lower - 1);
    }
};
// ---- tests ----
long long brute(const vector<int>& a, int lo, int hi) {
    long long c = 0;
    for (int i = 0; i < (int)a.size(); i++) for (int j = i + 1; j < (int)a.size(); j++) { long long s = (long long)a[i] + a[j]; if (s >= lo && s <= hi) c++; }
    return c;
}
int main() {
    bool ok = true;
    { vector<int> a{0,1,7,4,4,5}; ok &= Solution().countFairPairs(a, 3, 6) == 6; }
    { vector<int> a{1,7,9,2,5}; ok &= Solution().countFairPairs(a, 11, 11) == 1; }
    { vector<int> a{1000000000, 1000000000, -1000000000}; ok &= Solution().countFairPairs(a, -1000000000, 1000000000) == 2; }
    mt19937 rng(21);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> a(n); for (auto& x : a) x = (int)(rng() % 21) - 10;
        int lo = (int)(rng() % 31) - 15, hi = lo + rng() % 12;
        vector<int> b = a;
        if (Solution().countFairPairs(b, lo, hi) != brute(a, lo, hi)) ok = false;
    }
    cout << (ok ? "OK 2563" : "FAIL 2563") << "\n";
}
