// LC 2749 Minimum Operations to Make the Integer Zero
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int makeTheIntegerZero(int num1, int num2) {
        // k operations work iff x = num1 - k*num2 is a sum of exactly k powers of two,
        // i.e. popcount(x) <= k <= x.
        for (long long k = 1; k <= 60; k++) {
            long long x = num1 - k * num2;
            if (x < k) {
                if (num2 >= 0) break;              // x only shrinks further as k grows
                continue;
            }
            if (__builtin_popcountll(x) <= k) return k;
        }
        return -1;
    }
};
// ---- tests ----
int brute(int a, int b) {
    // reach[k][x]: x is a sum of exactly k powers of two (x small)
    const int X = 400;
    vector<vector<char>> reach(61, vector<char>(X + 1, 0)); reach[0][0] = 1;
    for (int k = 1; k <= 60; k++) for (int x = 0; x <= X; x++) if (reach[k-1][x]) for (int p = 1; x + p <= X; p *= 2) reach[k][x+p] = 1;
    for (int k = 1; k <= 60; k++) { long long x = a - (long long)k * b; if (x >= 0 && x <= X && reach[k][x]) return k; }
    return -1;
}
int main() {
    bool ok = true;
    auto chk = [&](int a, int b, int e) { if (Solution().makeTheIntegerZero(a, b) != e) ok = false, cout << "FAIL 2749 ex\n"; };
    chk(3, -2, 3); chk(5, 7, -1);
    for (int a = 1; a <= 30; a++) for (int b = -5; b <= 5; b++)
        if (Solution().makeTheIntegerZero(a, b) != brute(a, b)) { ok = false; cout << "FAIL 2749 brute " << a << " " << b << "\n"; }
    if (ok) cout << "OK 2749\n";
}
