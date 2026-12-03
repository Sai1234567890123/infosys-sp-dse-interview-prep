// LC 2019 The Score of Students Solving Math Expression
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int scoreOfStudents(string s, vector<int>& answers) {
        vector<int> num; vector<char> op;
        for (char c : s) { if (isdigit(c)) num.push_back(c - '0'); else op.push_back(c); }
        int k = num.size();
        // 1) correct value: multiplication first, then addition
        int correct = 0, term = num[0];
        for (int i = 0; i < k - 1; i++) {
            if (op[i] == '*') term *= num[i+1];
            else { correct += term; term = num[i+1]; }
        }
        correct += term;
        // 2) every value reachable with some order of operations, interval DP over operands.
        // Any value above 1000 is stored as BIG = 1001: it can only matter through "*0", which gives 0 either way.
        const int BIG = 1001;
        vector<vector<vector<int>>> can(k, vector<vector<int>>(k));
        for (int i = 0; i < k; i++) can[i][i] = {num[i]};
        for (int len = 2; len <= k; len++)
            for (int i = 0; i + len - 1 < k; i++) {
                int j = i + len - 1;
                bitset<BIG + 1> seen;
                for (int m = i; m < j; m++)                 // op[m] is the last operator applied
                    for (int a : can[i][m])
                        for (int b : can[m+1][j]) {
                            int v = (op[m] == '+') ? min(a + b, BIG) : min(a * b, BIG);
                            seen[v] = 1;
                        }
                for (int v = 0; v <= BIG; v++) if (seen[v]) can[i][j].push_back(v);
            }
        bitset<BIG + 1> wrongOrder;
        for (int v : can[0][k-1]) if (v <= 1000) wrongOrder[v] = 1;
        int score = 0;
        for (int a : answers) {
            if (a == correct) score += 5;
            else if (wrongOrder[a]) score += 2;           // reachable with a wrong order of operations
        }
        return score;
    }
};
// ---- tests ----
set<long long> allVals(vector<int>& num, vector<char>& op, int i, int j) {   // uncapped, exponential
    if (i == j) return {num[i]};
    set<long long> r;
    for (int m = i; m < j; m++) for (long long a : allVals(num, op, i, m)) for (long long b : allVals(num, op, m + 1, j)) r.insert(op[m] == '+' ? a + b : a * b);
    return r;
}
int main() {
    bool ok = true;
    { vector<int> a{20,13,42}; ok &= Solution().scoreOfStudents("7+3*1*2", a) == 7; }
    { vector<int> a{13,0,10,13,13,16,16}; ok &= Solution().scoreOfStudents("3+5*2", a) == 19; }
    { vector<int> a{12,9,6,4,8,6}; ok &= Solution().scoreOfStudents("6+0*1", a) == 10; }
    mt19937 rng(17);
    for (int it = 0; it < 300 && ok; it++) {
        int k = 2 + rng() % 6; string s; vector<int> num; vector<char> op;
        for (int i = 0; i < k; i++) { if (i) { char c = rng() % 2 ? '+' : '*'; s += c; op.push_back(c); } int d = rng() % 3 == 0 ? 9 : rng() % 10; s += char('0' + d); num.push_back(d); }
        long long correct = 0, term = num[0]; for (int i = 0; i < k - 1; i++) { if (op[i] == '*') term *= num[i+1]; else { correct += term; term = num[i+1]; } } correct += term;
        if (correct > 1000) continue;
        auto vals = allVals(num, op, 0, k - 1);
        vector<int> ans; int exp = 0;
        for (int t = 0; t < 30; t++) { int a = rng() % 2 ? (int)(rng() % 1001) : (int)min<long long>(1000, *next(vals.begin(), rng() % vals.size())); ans.push_back(a); exp += a == correct ? 5 : vals.count(a) ? 2 : 0; }
        if (Solution().scoreOfStudents(s, ans) != exp) { ok = false; cout << s << "\n"; }
    }
    cout << (ok ? "OK 2019" : "FAIL 2019") << "\n";
}
