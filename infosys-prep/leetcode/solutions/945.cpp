// LC 945 Minimum Increment to Make Array Unique
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minIncrementForUnique(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        long long moves = 0, next = 0;               // next = smallest value still free
        for (int x : nums) {
            long long target = max<long long>(x, next);   // can only go up, and must skip used values
            moves += target - x;
            next = target + 1;
        }
        return (int)moves;
    }
};
// ---- tests ----
int brute(vector<int> a) {   // try every order of assigning values greedily (each takes its smallest free value >= itself)
    sort(a.begin(), a.end()); int best = INT_MAX;
    do {
        set<int> used; int c = 0;
        for (int x : a) { int v = x; while (used.count(v)) v++; used.insert(v); c += v - x; }
        best = min(best, c);
    } while (next_permutation(a.begin(), a.end()));
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,2}; ok &= Solution().minIncrementForUnique(a) == 1; }
    { vector<int> a{3,2,1,2,1,7}; ok &= Solution().minIncrementForUnique(a) == 6; }
    mt19937 rng(107);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 7; vector<int> a(n); for (auto& x : a) x = rng() % 6;
        int b = brute(a);
        if (Solution().minIncrementForUnique(a) != b) ok = false;
    }
    cout << (ok ? "OK 945" : "FAIL 945") << "\n";
}
