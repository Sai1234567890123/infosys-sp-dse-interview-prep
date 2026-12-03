// LC 1625 Lexicographically Smallest String After Applying Operations
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string findLexSmallestString(string s, int a, int b) {
        // the state space is small (<= n rotations x 10 x 10 digit offsets), so BFS over all strings
        int n = s.size();
        unordered_set<string> seen{s};
        queue<string> q; q.push(s);
        string best = s;
        while (!q.empty()) {
            string cur = q.front(); q.pop();
            best = min(best, cur);
            string add = cur;                                   // op 1: add a to every odd index
            for (int i = 1; i < n; i += 2) add[i] = '0' + (add[i] - '0' + a) % 10;
            string rot = cur.substr(n - b) + cur.substr(0, n - b);   // op 2: rotate right by b
            for (auto& nx : {add, rot})
                if (seen.insert(nx).second) q.push(nx);
        }
        return best;
    }
};
// ---- tests ----
string brute(const string& s, int a, int b) {
    // direct enumeration: reachable rotations are multiples of g = gcd(b, n); odd positions get any
    // multiple of a; even positions too, but only when b is odd (rotation swaps parities)
    int n = s.size(), g = __gcd(b, n); string best = s;
    for (int r = 0; r < n; r += g) {
        string t = s.substr(n - r) + s.substr(0, n - r);
        for (int x = 0; x < 10; x++) for (int y = 0; y < (b % 2 ? 10 : 1); y++) {
            string u = t;
            for (int i = 1; i < n; i += 2) u[i] = '0' + (u[i] - '0' + a * x) % 10;
            for (int i = 0; i < n; i += 2) u[i] = '0' + (u[i] - '0' + a * y) % 10;
            best = min(best, u);
        }
    }
    return best;
}
int main() {
    bool ok = true;
    ok &= Solution().findLexSmallestString("5525", 9, 2) == "2050";
    ok &= Solution().findLexSmallestString("74", 5, 1) == "24";
    ok &= Solution().findLexSmallestString("0011", 4, 2) == "0011";
    if (!ok) { cout << "FAIL 1625 examples\n"; return 0; }
    mt19937 rng(137);
    for (int it = 0; it < 400; it++) {
        int n = 2 * (1 + rng() % 5); string s(n, '0'); for (auto& c : s) c = '0' + rng() % 10;
        int a = 1 + rng() % 9, b = 1 + rng() % (n - 1);
        if (Solution().findLexSmallestString(s, a, b) != brute(s, a, b)) { ok = false; break; }
    }
    { string s(100, '7'); ok &= Solution().findLexSmallestString(s, 3, 7).size() == 100; }
    cout << (ok ? "OK 1625" : "FAIL 1625 brute") << "\n";
}
