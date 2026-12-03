// LC 1247 Minimum Swaps to Make Strings Equal
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumSwap(string s1, string s2) {
        int xy = 0, yx = 0;                 // mismatches of type (x over y) and (y over x)
        for (size_t i = 0; i < s1.size(); i++) {
            if (s1[i] == 'x' && s2[i] == 'y') xy++;
            else if (s1[i] == 'y' && s2[i] == 'x') yx++;
        }
        if ((xy + yx) % 2) return -1;       // total x count is odd -> cannot split evenly
        // two "xy" pairs fix with 1 swap, same for "yx"; one leftover xy + yx needs 2 swaps
        return xy / 2 + yx / 2 + 2 * (xy % 2);
    }
};
// ---- tests ----
int brute(string a, string b) {             // BFS over (s1, s2)
    int n = a.size();
    map<pair<string,string>, int> d; queue<pair<string,string>> q;
    d[{a, b}] = 0; q.push({a, b});
    while (!q.empty()) {
        auto [x, y] = q.front(); q.pop();
        if (x == y) return d[{x, y}];
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) {
            string x2 = x, y2 = y; swap(x2[i], y2[j]);
            if (!d.count({x2, y2})) { d[{x2, y2}] = d[{x, y}] + 1; q.push({x2, y2}); }
        }
    }
    return -1;
}
int main() {
    bool ok = true;
    ok &= Solution().minimumSwap("xx", "yy") == 1;
    ok &= Solution().minimumSwap("xy", "yx") == 2;
    ok &= Solution().minimumSwap("xx", "xy") == -1;
    mt19937 rng(5);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 5; string a(n, 'x'), b(n, 'x');
        for (auto &c : a) c = rng() % 2 ? 'x' : 'y';
        for (auto &c : b) c = rng() % 2 ? 'x' : 'y';
        if (Solution().minimumSwap(a, b) != brute(a, b)) { ok = false; cout << "FAIL 1247 " << a << " " << b << "\n"; }
    }
    cout << (ok ? "OK 1247" : "FAIL 1247") << "\n";
}
