// LC 2147 Number of Ways to Divide a Long Corridor
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numberOfWays(string corridor) {
        const long long MOD = 1e9 + 7;
        vector<int> seats;
        for (int i = 0; i < (int)corridor.size(); i++)
            if (corridor[i] == 'S') seats.push_back(i);
        int s = seats.size();
        if (s == 0 || s % 2 == 1) return 0;          // seats must pair up exactly
        long long ways = 1;
        // between seat 2k-1 and seat 2k (0-based: 1&2, 3&4, ...) the divider can go in any gap
        for (int k = 2; k < s; k += 2)
            ways = ways * (seats[k] - seats[k - 1]) % MOD;
        return (int)ways;
    }
};
// ---- tests ----
int brute(const string& c) {
    int n = c.size(), cnt = 0;
    for (int mask = 0; mask < (1 << (n - 1)); mask++) {     // bit i = divider between i and i+1
        bool ok = true; int seats = 0;
        for (int i = 0; i < n; i++) { seats += c[i] == 'S';
            if (i == n - 1 || (mask >> i & 1)) { if (seats != 2) { ok = false; break; } seats = 0; } }
        cnt += ok;
    }
    return cnt;
}
int main() {
    bool ok = true;
    ok &= Solution().numberOfWays("SSPPSPS") == 3;
    ok &= Solution().numberOfWays("PPSPSP") == 1;
    ok &= Solution().numberOfWays("S") == 0;
    if (!ok) { cout << "FAIL 2147 examples\n"; return 0; }
    mt19937 rng(101);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 14; string c(n, 'P'); for (auto& ch : c) ch = rng() % 2 ? 'S' : 'P';
        if (Solution().numberOfWays(c) != brute(c)) { cout << "FAIL 2147 brute\n"; return 0; }
    }
    cout << "OK 2147\n";
}
