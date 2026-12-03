// LC 241 Different Ways to Add Parentheses
#include <bits/stdc++.h>
using namespace std;
class Solution {
    unordered_map<string, vector<int>> memo;     // sub-expression -> all its values
public:
    vector<int> diffWaysToCompute(string expression) {
        if (memo.count(expression)) return memo[expression];
        vector<int> res;
        for (int i = 0; i < (int)expression.size(); i++) {
            char c = expression[i];
            if (c != '+' && c != '-' && c != '*') continue;
            // this operator is the LAST one applied: split into left and right parts
            vector<int> L = diffWaysToCompute(expression.substr(0, i));
            vector<int> R = diffWaysToCompute(expression.substr(i + 1));
            for (int a : L)
                for (int b : R)
                    res.push_back(c == '+' ? a + b : c == '-' ? a - b : a * b);
        }
        if (res.empty()) res.push_back(stoi(expression));   // no operator: a plain number
        return memo[expression] = res;
    }
};
// ---- tests ----
// brute: bottom-up interval DP over tokens
vector<int> brute(const string& e) {
    vector<long long> nums; vector<char> ops; long long cur = 0;
    for (char c : e) { if (isdigit(c)) cur = cur * 10 + (c - '0'); else { nums.push_back(cur); cur = 0; ops.push_back(c); } }
    nums.push_back(cur);
    int n = nums.size();
    vector<vector<vector<int>>> dp(n, vector<vector<int>>(n));
    for (int i = 0; i < n; i++) dp[i][i] = {(int)nums[i]};
    for (int len = 2; len <= n; len++) for (int i = 0; i + len - 1 < n; i++) {
        int j = i + len - 1;
        for (int k = i; k < j; k++) for (int a : dp[i][k]) for (int b : dp[k + 1][j]) {
            char o = ops[k]; dp[i][j].push_back(o == '+' ? a + b : o == '-' ? a - b : a * b); }
    }
    return dp[0][n - 1];
}
int main() {
    bool ok = true;
    auto chk = [&](string e, vector<int> exp) { auto r = Solution().diffWaysToCompute(e); sort(r.begin(), r.end()); sort(exp.begin(), exp.end()); return r == exp; };
    ok &= chk("2-1-1", {0, 2});
    ok &= chk("2*3-4*5", {-34, -14, -10, -10, 10});
    if (!ok) { cout << "FAIL 241 examples\n"; return 0; }
    mt19937 rng(19); long long cat[8] = {1, 1, 2, 5, 14, 42, 132, 429};
    for (int it = 0; it < 400; it++) {
        int k = rng() % 6; string e = to_string(rng() % 100);
        for (int i = 0; i < k; i++) { e += "+-*"[rng() % 3]; e += to_string(rng() % 100); }
        auto r = Solution().diffWaysToCompute(e), b = brute(e);
        sort(r.begin(), r.end()); sort(b.begin(), b.end());
        if (r != b || (long long)r.size() != cat[k]) { cout << "FAIL 241 brute " << e << "\n"; return 0; }
    }
    cout << "OK 241\n";
}
