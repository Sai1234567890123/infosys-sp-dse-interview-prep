// LC 372 Super Pow
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int superPow(int a, vector<int>& b) {
        const int M = 1337;
        int res = 1;
        a %= M;
        // a^(10*q + d) = (a^q)^10 * a^d : read b's digits from left to right
        for (int d : b) res = powmod(res, 10, M) * powmod(a, d, M) % M;
        return res;
    }
private:
    int powmod(int x, int e, int M) {   // fast exponentiation, values stay < 1337^2
        int r = 1; x %= M;
        while (e) { if (e & 1) r = r * x % M; x = x * x % M; e >>= 1; }
        return r;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](int a, vector<int> b, int exp) { int r = Solution().superPow(a, b); if (r != exp) { ok = false; printf("FAIL 372 got %d exp %d\n", r, exp); } };
    chk(2, {3}, 8); chk(2, {1,0}, 1024); chk(1, {4,3,3,8,5,2}, 1); chk(2147483647, {2,0,0}, 1198);
    mt19937 rng(27);
    for (int t = 0; t < 300; t++) {   // brute: multiply b times
        int a = rng() % 100000 + 1, e = rng() % 5000; vector<int> b; for (char c : to_string(e)) b.push_back(c - '0');
        long long r = 1; for (int i = 0; i < e; i++) r = r * (a % 1337) % 1337; chk(a, b, (int)r);
    }
    if (ok) puts("OK 372");
}
