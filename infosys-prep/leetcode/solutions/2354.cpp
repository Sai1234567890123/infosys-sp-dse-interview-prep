// LC 2354 Number of Excellent Pairs
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long countExcellentPairs(vector<int>& nums, int k) {
        // bits(a AND b) + bits(a OR b) = bits(a) + bits(b), so only popcounts matter
        unordered_set<int> distinct(nums.begin(), nums.end());   // pairs are of values, so drop duplicates
        long long cnt[32] = {0};
        for (int x : distinct) cnt[__builtin_popcount(x)]++;
        long long ans = 0;
        for (int i = 0; i < 32; i++)
            for (int j = 0; j < 32; j++)
                if (i + j >= k) ans += cnt[i] * cnt[j];        // ordered pairs, (a, a) included
        return ans;
    }
};
// ---- tests ----
long long brute(vector<int>& nums, int k) {
    set<int> s(nums.begin(), nums.end()); long long c = 0;
    for (int a : s) for (int b : s) if (__builtin_popcount(a & b) + __builtin_popcount(a | b) >= k) c++;
    return c;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,3,1}; ok &= Solution().countExcellentPairs(a, 3) == 5; }
    { vector<int> a{5,1,1}; ok &= Solution().countExcellentPairs(a, 10) == 0; }
    if (!ok) { cout << "FAIL 2354 examples\n"; return 0; }
    mt19937 rng(127);
    for (int it = 0; it < 400; it++) {
        int n = 1 + rng() % 20; vector<int> a(n); for (auto &x : a) x = 1 + rng() % 200; int k = 1 + rng() % 16;
        if (Solution().countExcellentPairs(a, k) != brute(a, k)) { cout << "FAIL 2354 brute\n"; return 0; }
    }
    cout << "OK 2354\n";
}
