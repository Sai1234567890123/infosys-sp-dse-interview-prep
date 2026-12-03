// LC 2055 Plates Between Candles
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> platesBetweenCandles(string s, vector<vector<int>>& queries) {
        int n = s.size();
        vector<int> plates(n + 1, 0), prevCandle(n), nextCandle(n);
        for (int i = 0; i < n; i++) plates[i + 1] = plates[i] + (s[i] == '*');   // prefix count of plates
        for (int i = 0, last = -1; i < n; i++) { if (s[i] == '|') last = i; prevCandle[i] = last; }
        for (int i = n - 1, last = n; i >= 0; i--) { if (s[i] == '|') last = i; nextCandle[i] = last; }
        vector<int> ans;
        for (auto& q : queries) {
            // the counted plates lie between the first candle at/after l and the last candle at/before r
            int a = nextCandle[q[0]], b = prevCandle[q[1]];
            ans.push_back(a < b ? plates[b] - plates[a] : 0);
        }
        return ans;
    }
};
// ---- tests ----
vector<int> brute(string& s, vector<vector<int>>& qs) {
    vector<int> r;
    for (auto& q : qs) {
        int c = 0;
        for (int i = q[0]; i <= q[1]; i++) if (s[i] == '*') {
            bool L = false, R = false;
            for (int j = q[0]; j < i; j++) L |= s[j] == '|';
            for (int j = i + 1; j <= q[1]; j++) R |= s[j] == '|';
            c += L && R;
        }
        r.push_back(c);
    }
    return r;
}
int main() {
    bool ok = true;
    {
        vector<vector<int>> q = {{2,5},{5,9}}; if (Solution().platesBetweenCandles("**|**|***|", q) != vector<int>{2,3}) { ok = false; cout << "FAIL 2055 ex1\n"; }
    }
    {
        vector<vector<int>> q = {{1,17},{4,5},{14,17},{5,11},{15,16}};
        if (Solution().platesBetweenCandles("***|**|*****|**||**|*", q) != vector<int>{9,0,0,0,0}) { ok = false; cout << "FAIL 2055 ex2\n"; }
    }
    mt19937 rng(33);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 15 + 3; string s(n, '*'); for (auto& c : s) c = rng() % 3 ? '*' : '|';
        vector<vector<int>> qs; for (int i = 0; i < 6; i++) { int a = rng() % n, b = rng() % n; if (a > b) swap(a, b); qs.push_back({a, b}); }
        if (Solution().platesBetweenCandles(s, qs) != brute(s, qs)) { ok = false; cout << "FAIL 2055 brute\n"; }
    }
    if (ok) cout << "OK 2055\n";
}
