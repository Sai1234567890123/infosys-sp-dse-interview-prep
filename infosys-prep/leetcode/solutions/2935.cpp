// LC 2935 Maximum Strong Pair XOR II
#include <bits/stdc++.h>
using namespace std;
class Solution {
    static const int B = 20;                             // values < 2^20
    vector<array<int, 2>> ch;                            // binary trie children
    vector<int> cnt;                                     // how many numbers pass through each node
    void add(int x, int d) {
        int u = 0;
        for (int b = B - 1; b >= 0; b--) {
            int bit = x >> b & 1;
            if (!ch[u][bit]) { ch[u][bit] = ch.size(); ch.push_back({0, 0}); cnt.push_back(0); }
            u = ch[u][bit];
            cnt[u] += d;                                 // d = +1 insert, -1 erase
        }
    }
    int bestXor(int x) {                                 // max x ^ y over y currently in the trie
        int u = 0, res = 0;
        for (int b = B - 1; b >= 0; b--) {
            int want = (x >> b & 1) ^ 1;                 // prefer the opposite bit
            int v = ch[u][want];
            if (v && cnt[v] > 0) { res |= 1 << b; u = v; }
            else u = ch[u][want ^ 1];
        }
        return res;
    }
public:
    int maximumStrongPairXor(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        ch.assign(1, {0, 0}); cnt.assign(1, 0);
        int ans = 0, l = 0;
        for (int r = 0; r < (int)nums.size(); r++) {     // nums[r] is the larger element y
            add(nums[r], 1);
            while (2LL * nums[l] < nums[r]) add(nums[l++], -1);   // strong needs y - x <= x, i.e. y <= 2x
            ans = max(ans, bestXor(nums[r]));
        }
        return ans;
    }
};
// ---- tests ----
int brute(vector<int> a) {
    int best = 0;
    for (int x : a) for (int y : a) if (abs(x - y) <= min(x, y)) best = max(best, x ^ y);
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,3,4,5}; ok &= Solution().maximumStrongPairXor(a) == 7; }
    { vector<int> a{10,100}; ok &= Solution().maximumStrongPairXor(a) == 0; }
    { vector<int> a{500,520,2500,3000}; ok &= Solution().maximumStrongPairXor(a) == 1020; }
    mt19937 rng(24);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 15; vector<int> a(n); int R = it % 2 ? 64 : (1 << 20) - 1; for (auto& x : a) x = 1 + rng() % R;
        auto b = a;
        if (Solution().maximumStrongPairXor(a) != brute(b)) ok = false;
    }
    cout << (ok ? "OK 2935" : "FAIL 2935") << "\n";
}
