// LC 553 Optimal Division
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string optimalDivision(vector<int>& nums) {
        // nums[0] is always a numerator and nums[1] always a denominator.
        // Grouping the rest as a/(b/c/d/...) = a*c*d*.../b puts every other number in the numerator,
        // which is the largest possible value since all numbers are >= 2.
        int n = nums.size();
        string s = to_string(nums[0]);
        if (n == 1) return s;
        if (n == 2) return s + "/" + to_string(nums[1]);   // brackets would be redundant
        s += "/(" + to_string(nums[1]);
        for (int i = 2; i < n; i++) s += "/" + to_string(nums[i]);
        return s + ")";
    }
};
// ---- tests ----
size_t pos_; string src_;
double expr();
double term() {
    if (src_[pos_] == '(') { pos_++; double v = expr(); pos_++; return v; }
    double v = 0; while (pos_ < src_.size() && isdigit(src_[pos_])) v = v * 10 + (src_[pos_++] - '0');
    return v;
}
double expr() { double v = term(); while (pos_ < src_.size() && src_[pos_] == '/') { pos_++; v /= term(); } return v; }
double evalStr(const string& s) { src_ = s; pos_ = 0; return expr(); }
int main() {
    bool ok = true;
    { vector<int> a{1000,100,10,2}; ok &= Solution().optimalDivision(a) == "1000/(100/10/2)"; }
    { vector<int> a{2,3,4}; ok &= Solution().optimalDivision(a) == "2/(3/4)"; }
    { vector<int> a{5}; ok &= Solution().optimalDivision(a) == "5"; }
    { vector<int> a{5,7}; ok &= Solution().optimalDivision(a) == "5/7"; }
    mt19937 rng(127);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 7; vector<int> a(n); for (auto& v : a) v = 2 + rng() % 50;
        // brute: interval DP over all bracketings, tracking max and min values
        vector<vector<double>> mx(n, vector<double>(n)), mn(n, vector<double>(n));
        for (int i = 0; i < n; i++) mx[i][i] = mn[i][i] = a[i];
        for (int len = 2; len <= n; len++) for (int i = 0; i + len - 1 < n; i++) {
            int j = i + len - 1; mx[i][j] = -1e300; mn[i][j] = 1e300;
            for (int k = i; k < j; k++) { mx[i][j] = max(mx[i][j], mx[i][k] / mn[k + 1][j]); mn[i][j] = min(mn[i][j], mn[i][k] / mx[k + 1][j]); }
        }
        double got = evalStr(Solution().optimalDivision(a));
        if (fabs(got - mx[0][n - 1]) > 1e-9 * max(1.0, mx[0][n - 1])) ok = false;
    }
    cout << (ok ? "OK 553" : "FAIL 553") << "\n";
}
