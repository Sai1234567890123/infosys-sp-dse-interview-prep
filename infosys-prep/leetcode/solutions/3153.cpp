// LC 3153 Sum of Digit Differences of All Pairs
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long sumDigitDifferences(vector<int>& nums) {
        long long n = nums.size(), total = 0;
        int digits = to_string(nums[0]).size();          // all numbers have the same length
        for (int p = 0; p < digits; p++) {               // each position contributes independently
            long long cnt[10] = {0};
            for (int &x : nums) { cnt[x % 10]++; x /= 10; }   // take the last digit, then drop it
            long long same = 0;
            for (int d = 0; d < 10; d++) same += cnt[d] * (cnt[d] - 1) / 2;
            total += n * (n - 1) / 2 - same;             // pairs whose digits differ at this position
        }
        return total;
    }
};
// ---- tests ----
long long brute(vector<int> a) {
    long long c = 0;
    for (size_t i = 0; i < a.size(); i++) for (size_t j = i + 1; j < a.size(); j++) {
        string x = to_string(a[i]), y = to_string(a[j]);
        for (size_t k = 0; k < x.size(); k++) c += x[k] != y[k];
    }
    return c;
}
int main() {
    bool ok = true;
    { vector<int> a{13,23,12}; ok &= Solution().sumDigitDifferences(a) == 4; }
    { vector<int> a{10,10,10,10}; ok &= Solution().sumDigitDifferences(a) == 0; }
    mt19937 rng(3153);
    for (int it = 0; it < 500 && ok; it++) {
        int len = 1 + rng() % 4, n = 2 + rng() % 10; vector<int> a(n);
        int lo = 1; for (int i = 1; i < len; i++) lo *= 10;
        for (auto &x : a) x = lo + rng() % (lo * 9);   // exactly len digits
        vector<int> c = a;
        if (Solution().sumDigitDifferences(c) != brute(a)) { ok = false; cout << "FAIL 3153 brute\n"; }
    }
    cout << (ok ? "OK 3153" : "FAIL 3153") << "\n";
}
