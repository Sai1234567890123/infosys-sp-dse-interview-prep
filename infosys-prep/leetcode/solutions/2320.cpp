// LC 2320 Count Number of Ways to Place Houses
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countHousePlacements(int n) {
        const long long MOD = 1e9 + 7;
        // one side: empty[i], house[i] = ways where plot i is empty / has a house
        long long empty = 1, house = 1;                 // n = 1
        for (int i = 2; i <= n; i++) {
            long long ne = (empty + house) % MOD;       // empty plot can follow anything
            long long nh = empty;                       // house only after an empty plot
            empty = ne; house = nh;
        }
        long long one = (empty + house) % MOD;
        return one * one % MOD;                         // the two sides are independent
    }
};
// ---- tests ----
long long brute(int n) {
    long long side = 0;
    for (int m = 0; m < (1 << n); m++) if (!(m & (m >> 1))) side++;
    return side * side;
}
int main() {
    bool ok = true;
    ok &= Solution().countHousePlacements(1) == 4;
    ok &= Solution().countHousePlacements(2) == 9;
    for (int n = 1; n <= 15 && ok; n++) ok &= Solution().countHousePlacements(n) == brute(n);
    cout << (ok ? "OK 2320" : "FAIL 2320") << endl;
}
