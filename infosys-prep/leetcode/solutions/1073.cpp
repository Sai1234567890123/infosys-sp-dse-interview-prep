// LC 1073 Adding Two Negabinary Numbers
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> addNegabinary(vector<int>& arr1, vector<int>& arr2) {
        vector<int> res;                       // built from least significant bit
        int i = (int)arr1.size() - 1, j = (int)arr2.size() - 1, carry = 0;
        while (i >= 0 || j >= 0 || carry != 0) {
            int s = carry;
            if (i >= 0) s += arr1[i--];
            if (j >= 0) s += arr2[j--];
            res.push_back(s & 1);              // s in [-1, 3]; bit is s mod 2 (works for -1 too)
            carry = -(s >> 1);                 // base is -2, so the carry flips sign
        }
        while (res.size() > 1 && res.back() == 0) res.pop_back();   // drop leading zeros
        reverse(res.begin(), res.end());
        return res;
    }
};
// ---- tests ----
long long val(const vector<int>& a) { long long v = 0; for (int b : a) v = v * -2 + b; return v; }
vector<int> toNeg(long long v) {
    if (v == 0) return {0};
    vector<int> r;
    while (v != 0) { long long b = ((v % 2) + 2) % 2; r.push_back((int)b); v = (v - b) / -2; }
    reverse(r.begin(), r.end()); return r;
}
int main() {
    bool ok = true;
    { vector<int> a{1,1,1,1,1}, b{1,0,1}; ok &= Solution().addNegabinary(a, b) == vector<int>{1,0,0,0,0}; }
    { vector<int> a{0}, b{0}; ok &= Solution().addNegabinary(a, b) == vector<int>{0}; }
    { vector<int> a{0}, b{1}; ok &= Solution().addNegabinary(a, b) == vector<int>{1}; }
    mt19937 rng(7);
    for (int it = 0; it < 500 && ok; it++) {
        long long x = (long long)(rng() % 2001) - 1000, y = (long long)(rng() % 2001) - 1000;
        vector<int> a = toNeg(x), b = toNeg(y);
        if (val(a) != x) { ok = false; break; }
        vector<int> r = Solution().addNegabinary(a, b);
        if (r != toNeg(x + y)) ok = false;
    }
    cout << (ok ? "OK 1073" : "FAIL 1073") << "\n";
}
