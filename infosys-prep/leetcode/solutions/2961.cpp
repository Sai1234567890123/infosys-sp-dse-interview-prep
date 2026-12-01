// LC 2961 Double Modular Exponentiation
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // fast exponentiation: base^e mod m by squaring
    long long power(long long base, long long e, long long m) {
        long long r = 1 % m; base %= m;
        while (e) {
            if (e & 1) r = r * base % m;
            base = base * base % m;
            e >>= 1;
        }
        return r;
    }
public:
    vector<int> getGoodIndices(vector<vector<int>>& variables, int target) {
        vector<int> res;
        for (int i = 0; i < (int)variables.size(); i++) {
            auto &v = variables[i];   // [a, b, c, m]
            if (power(power(v[0], v[1], 10), v[2], v[3]) == target) res.push_back(i);
        }
        return res;
    }
};
// ---- tests ----
int main() {
    bool ok = true; Solution s;
    { vector<vector<int>> v{{2,3,3,10},{3,3,3,1},{6,1,1,4}}; if (s.getGoodIndices(v, 2) != vector<int>{0,2}) ok = false; }
    { vector<vector<int>> v{{39,3,1000,1000}}; if (!s.getGoodIndices(v, 17).empty()) ok = false; }
    mt19937 rng(33);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 5 + 1, tg = rng() % 10; vector<vector<int>> v(n); vector<int> e;
        for (int i = 0; i < n; i++) {
            int a = rng() % 1000 + 1, b = rng() % 1000 + 1, c = rng() % 1000 + 1, m = rng() % 12 + 1; v[i] = {a, b, c, m};
            int x = 1; for (int j = 0; j < b; j++) x = x * a % 10;
            int y = 1 % m; for (int j = 0; j < c; j++) y = y * x % m;
            if (y == tg) e.push_back(i);
        }
        if (s.getGoodIndices(v, tg) != e) ok = false;
    }
    puts(ok ? "OK 2961" : "FAIL 2961");
}
