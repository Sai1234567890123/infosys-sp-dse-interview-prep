// LC 3115 Maximum Prime Difference
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximumPrimeDifference(vector<int>& nums) {
        auto isPrime = [](int x) {
            if (x < 2) return false;
            for (int d = 2; d * d <= x; d++) if (x % d == 0) return false;
            return true;
        };
        int n = nums.size(), first = 0, last = n - 1;
        while (!isPrime(nums[first])) first++;   // leftmost prime
        while (!isPrime(nums[last])) last--;     // rightmost prime
        return last - first;                     // farthest pair is always first and last
    }
};
// ---- tests ----
bool isP(int x) { if (x < 2) return false; for (int d = 2; d < x; d++) if (x % d == 0) return false; return true; }
int brute(const vector<int>& a) {
    int best = -1, n = a.size();
    for (int i = 0; i < n; i++) for (int j = i; j < n; j++) if (isP(a[i]) && isP(a[j])) best = max(best, j - i);
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{4,2,9,5,3}; ok &= Solution().maximumPrimeDifference(a) == 3; }
    { vector<int> a{4,8,2,8}; ok &= Solution().maximumPrimeDifference(a) == 0; }
    mt19937 rng(19);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> a(n); for (auto &x : a) x = 1 + rng() % 100;
        a[rng() % n] = 7;   // at least one prime
        if (Solution().maximumPrimeDifference(a) != brute(a)) ok = false;
    }
    cout << (ok ? "OK 3115" : "FAIL 3115") << "\n";
}
