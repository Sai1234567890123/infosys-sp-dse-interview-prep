// LC 3348 Smallest Divisible Digit Product II
#include <bits/stdc++.h>
using namespace std;
class Solution {
    static constexpr int P[4] = {2, 3, 5, 7};
    int E[10][4];                            // E[d][j] = exponent of prime P[j] in digit d
    // fewest digits whose product has at least the exponents need[] (count of 2s, 3s, 5s, 7s)
    static int minCount(const array<int, 4>& need) {
        int a = need[0], b = need[1];
        int cnt = need[2] + need[3] + b / 2 + a / 3;    // 5s, 7s, 9s, 8s
        int ra = a % 3, rb = b % 2;
        if (ra == 2 && rb == 1) cnt += 2;              // 2^2*3 needs two digits (2,6)
        else if (ra > 0 || rb > 0) cnt += 1;           // one of 2, 4, 3, 6
        return cnt;
    }
    // smallest string of exactly len zero-free digits meeting need (len >= minCount)
    static string fill(const array<int, 4>& need, int len) {
        int a = need[0], b = need[1];
        string d(need[3], '7');
        d += string(need[2], '5') + string(b / 2, '9') + string(a / 3, '8');
        int ra = a % 3, rb = b % 2;
        if (ra == 2 && rb == 1) d += "26";
        else if (ra == 1 && rb == 1) d += "6";
        else if (ra == 2) d += "4";
        else if (ra == 1) d += "2";
        else if (rb == 1) d += "3";
        sort(d.begin(), d.end());                      // small digits first
        return string(len - d.size(), '1') + d;        // pad with leading 1s
    }
public:
    string smallestNumber(string num, long long t) {
        array<int, 4> need{};
        for (int j = 0; j < 4; j++) while (t % P[j] == 0) { t /= P[j]; need[j]++; }
        if (t != 1) return "-1";                       // a prime factor > 7 can never appear
        for (int d = 0; d < 10; d++) for (int j = 0; j < 4; j++) { E[d][j] = 0; int x = d; while (x && x % P[j] == 0) { x /= P[j]; E[d][j]++; } }
        int n = num.size();
        int z = n;                                     // first zero; a kept prefix cannot pass it
        for (int i = 0; i < n; i++) if (num[i] == '0') { z = i; break; }
        // pre[i] = prime exponents of digits num[0..i-1] (only needed for i <= z)
        vector<array<int, 4>> pre(min(z, n - 1) + 2);
        for (int i = 0; i + 1 < (int)pre.size(); i++)
            for (int j = 0; j < 4; j++) pre[i + 1][j] = pre[i][j] + E[num[i] - '0'][j];
        auto rest = [&](const array<int, 4>& have) { array<int, 4> r; for (int j = 0; j < 4; j++) r[j] = max(0, need[j] - have[j]); return r; };
        if (z == n && minCount(rest(pre[n])) == 0) return num;   // num itself works
        // keep the longest prefix num[0..i-1], raise digit i, fill the rest as small as possible
        for (int i = min(z, n - 1); i >= 0; i--) {
            for (int d = num[i] - '0' + 1; d <= 9; d++) {
                array<int, 4> have = pre[i];
                for (int j = 0; j < 4; j++) have[j] += E[d][j];
                array<int, 4> r = rest(have);
                if (minCount(r) <= n - i - 1)
                    return num.substr(0, i) + char('0' + d) + fill(r, n - i - 1);
            }
        }
        int len = max(n + 1, minCount(need));          // otherwise use a longer number
        return fill(need, len);
    }
};
// ---- tests ----
string brute(long long num, long long t) {
    for (long long x = num; x < 10000000; x++) {
        long long p = 1, y = x; bool zf = true;
        while (y) { int d = y % 10; if (!d) { zf = false; break; } p = p * d % t; y /= 10; }
        if (zf && p % t == 0) return to_string(x);
    }
    return "?";
}
int main() {
    bool ok = true;
    ok &= Solution().smallestNumber("1234", 256) == "1488";
    ok &= Solution().smallestNumber("12355", 50) == "12355";
    ok &= Solution().smallestNumber("11111", 26) == "-1";
    if (!ok) { cout << "FAIL 3348 examples\n"; return 0; }
    mt19937 rng(31);
    for (int it = 0; it < 400; it++) {
        long long num = 10 + rng() % 9990;                         // 2..4 digits
        long long t = 1; int pr[4] = {2, 3, 5, 7};
        int digitsNeeded = 0;
        for (int j = 0; j < 4; j++) { int e = rng() % 4; for (int q = 0; q < e; q++) t *= pr[j]; }
        // keep the brute force fast: skip targets needing many digits
        { array<int,4> nd{}; long long tt = t; for (int j = 0; j < 4; j++) while (tt % pr[j] == 0) { tt /= pr[j]; nd[j]++; }
          digitsNeeded = nd[2] + nd[3] + nd[1] / 2 + nd[0] / 3 + 2; }
        if (digitsNeeded > 6) continue;
        string got = Solution().smallestNumber(to_string(num), t), exp = brute(num, t);
        if (got != exp) { cout << "FAIL 3348 brute " << num << " " << t << " got " << got << " exp " << exp << "\n"; return 0; }
    }
    for (int it = 0; it < 50; it++) {   // a prime factor above 7 gives -1
        long long num = 10 + rng() % 9990; long long t = (rng() % 20 + 1) * 11;
        if (Solution().smallestNumber(to_string(num), t) != "-1") { cout << "FAIL 3348 -1 case\n"; return 0; }
    }
    // large input speed check
    string big(200000, '9'); big[0] = '1'; big[5] = '0';
    auto r = Solution().smallestNumber(big, 100000000000000LL);
    if (r.size() != 200000) { cout << "FAIL 3348 big\n"; return 0; }
    cout << "OK 3348\n";
}
