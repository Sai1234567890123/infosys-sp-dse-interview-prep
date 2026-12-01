// LC 2683 Neighboring Bitwise XOR
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool doesValidArrayExist(vector<int>& derived) {
        // XOR of all derived[i] = XOR of every original value twice = 0
        int x = 0;
        for (int d : derived) x ^= d;
        return x == 0;
    }
};
// ---- tests ----
bool brute(vector<int>& d) {
    int n = d.size();
    for (int m = 0; m < (1 << n); m++) { bool g = true; for (int i = 0; i < n; i++) if ((((m >> i) & 1) ^ ((m >> ((i + 1) % n)) & 1)) != d[i]) g = false; if (g) return true; }
    return false;
}
int main() {
    bool ok = true;
    { vector<int> d{1,1,0}; ok &= Solution().doesValidArrayExist(d) == true; }
    { vector<int> d{1,1}; ok &= Solution().doesValidArrayExist(d) == true; }
    { vector<int> d{1,0}; ok &= Solution().doesValidArrayExist(d) == false; }
    mt19937 rng(13);
    for (int t = 0; t < 300 && ok; t++) { int n = 1 + rng() % 8; vector<int> d(n); for (auto& x : d) x = rng() % 2; ok &= Solution().doesValidArrayExist(d) == brute(d); }
    puts(ok ? "OK 2683" : "FAIL 2683");
}
