// LC 2081 Sum of k-Mirror Numbers
#include <bits/stdc++.h>
using namespace std;
class Solution {
    bool palinBaseK(long long x, int k) {
        int d[64], len = 0;
        while (x) { d[len++] = x % k; x /= k; }
        for (int i = 0, j = len - 1; i < j; i++, j--) if (d[i] != d[j]) return false;
        return true;
    }
public:
    long long kMirror(int k, int n) {
        long long sum = 0; int found = 0;
        // generate base-10 palindromes in increasing order: by length, then by their first half
        for (int len = 1; found < n; len++) {
            int half = (len + 1) / 2;
            long long lo = 1; for (int i = 1; i < half; i++) lo *= 10;
            for (long long h = lo; h < lo * 10 && found < n; h++) {
                long long p = h, t = (len % 2) ? h / 10 : h;   // odd length: middle digit not mirrored
                while (t) { p = p * 10 + t % 10; t /= 10; }
                if (palinBaseK(p, k)) { sum += p; found++; }
            }
        }
        return sum;
    }
};
// ---- tests ----
bool pal(long long x, int b) { vector<int> d; while (x) { d.push_back(x % b); x /= b; } return equal(d.begin(), d.end(), d.rbegin()); }
int main() {
    bool ok = true;
    ok &= Solution().kMirror(2, 5) == 25;
    ok &= Solution().kMirror(3, 7) == 499;
    ok &= Solution().kMirror(7, 17) == 20379000;
    for (int k = 2; k <= 9 && ok; k++) {                 // brute: scan integers up to 2e6
        long long s = 0; int cnt = 0;
        for (long long x = 1; x <= 2000000; x++) if (pal(x, 10) && pal(x, k)) {
            s += x; cnt++;
            if (Solution().kMirror(k, cnt) != s) { ok = false; cout << "mismatch k=" << k << " n=" << cnt << "\n"; break; }
        }
    }
    auto t0 = chrono::steady_clock::now();
    for (int k = 2; k <= 9; k++) Solution().kMirror(k, 30);
    double ms = chrono::duration<double, milli>(chrono::steady_clock::now() - t0).count();
    if (ms > 2000) { ok = false; cout << "slow " << ms << "ms\n"; }
    cout << (ok ? "OK 2081" : "FAIL 2081") << "\n";
}
