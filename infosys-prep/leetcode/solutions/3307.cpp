// LC 3307 Find the K-th Character in String Game II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    char kthCharacter(long long k, vector<int>& operations) {
        long long x = k - 1;                     // 0-indexed position
        int shift = 0;
        // after operation i the word doubles; bit i of x says the position is in the new (copied) half,
        // which was copied from x - 2^i and shifted by 1 if operations[i] == 1
        for (int i = 0; x > 0; i++, x >>= 1)
            if (x & 1) shift += operations[i];
        return 'a' + shift % 26;                 // 'z' wraps around to 'a'
    }
};
// ---- tests ----
char brute(long long k, vector<int> ops) {
    string w = "a";
    for (int o : ops) { if ((long long)w.size() >= k) break; string c = w; if (o) for (auto& ch : c) ch = ch == 'z' ? 'a' : ch + 1; w += c; }
    return w[k - 1];
}
int main() {
    bool ok = true;
    { vector<int> o{0,0,0}; ok &= Solution().kthCharacter(5, o) == 'a'; }
    { vector<int> o{0,1,0,1}; ok &= Solution().kthCharacter(10, o) == 'b'; }
    { vector<int> o(30, 1); ok &= Solution().kthCharacter(1LL << 30, o) == 'e'; }   // 30 shifts wrap past 'z'
    mt19937 rng(19);
    for (int it = 0; it < 400 && ok; it++) {
        int L = 1 + rng() % 14; vector<int> o(L); for (auto& x : o) x = rng() % 2;
        long long k = 1 + rng() % (1LL << L);
        if (Solution().kthCharacter(k, o) != brute(k, o)) ok = false;
    }
    cout << (ok ? "OK 3307" : "FAIL 3307") << "\n";
}
