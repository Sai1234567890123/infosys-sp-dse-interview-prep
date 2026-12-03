// LC 810 Chalkboard XOR Game
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool xorGame(vector<int>& nums) {
        int x = 0;
        for (int v : nums) x ^= v;
        // XOR already 0: Alice wins at once. Even count: Alice always has a safe move
        // (if every removal made XOR 0, all numbers would equal x and their XOR would be 0).
        return x == 0 || nums.size() % 2 == 0;
    }
};
// ---- tests ----
vector<int> A; map<int, bool> memo;
bool win(int mask) {                 // current player to move with the numbers in mask
    int x = 0; for (int i = 0; i < (int)A.size(); i++) if (mask >> i & 1) x ^= A[i];
    if (x == 0) return true;
    if (memo.count(mask)) return memo[mask];
    bool res = false;
    for (int i = 0; i < (int)A.size() && !res; i++) if (mask >> i & 1) {
        if ((x ^ A[i]) == 0) continue;          // this erase makes XOR 0: losing move
        if (!win(mask ^ (1 << i))) res = true;
    }
    return memo[mask] = res;
}
int main() {
    bool ok = true;
    { vector<int> a{1,1,2}; ok &= Solution().xorGame(a) == false; }
    { vector<int> a{0,1}; ok &= Solution().xorGame(a) == true; }
    { vector<int> a{1,2,3}; ok &= Solution().xorGame(a) == true; }
    if (!ok) { cout << "FAIL 810 examples\n"; return 0; }
    mt19937 rng(59);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 9; A.assign(n, 0); for (auto &x : A) x = rng() % 8;
        memo.clear();
        vector<int> a = A;
        if (Solution().xorGame(a) != win((1 << n) - 1)) { cout << "FAIL 810 brute\n"; return 0; }
    }
    cout << "OK 810\n";
}
