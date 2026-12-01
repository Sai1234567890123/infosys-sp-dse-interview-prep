// LC 2261 K Divisible Elements Subarrays
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countDistinct(vector<int>& nums, int k, int p) {
        // trie of subarrays: each new trie node = a new distinct subarray
        vector<map<int, int>> trie(1);
        int n = nums.size(), distinct = 0;
        for (int i = 0; i < n; i++) {
            int node = 0, divisible = 0;
            for (int j = i; j < n; j++) {               // extend subarray nums[i..j]
                if (nums[j] % p == 0 && ++divisible > k) break;
                auto it = trie[node].find(nums[j]);
                if (it == trie[node].end()) {           // first time we see this subarray
                    trie[node][nums[j]] = trie.size();
                    node = trie.size();
                    trie.emplace_back();
                    distinct++;
                } else node = it->second;
            }
        }
        return distinct;
    }
};
// ---- tests ----
int brute(vector<int>& a, int k, int p) {
    set<vector<int>> s;
    for (int i = 0; i < (int)a.size(); i++) for (int j = i; j < (int)a.size(); j++) { int c = 0; for (int t = i; t <= j; t++) c += a[t] % p == 0; if (c <= k) s.insert(vector<int>(a.begin() + i, a.begin() + j + 1)); }
    return s.size();
}
int main() {
    bool ok = true;
    { vector<int> a{2,3,3,2,2}; ok &= Solution().countDistinct(a,2,2) == 11; }
    { vector<int> a{1,2,3,4}; ok &= Solution().countDistinct(a,4,1) == 10; }
    mt19937 rng(25);
    for (int t = 0; t < 300 && ok; t++) { int n = 1 + rng() % 9, k = 1 + rng() % n, p = 1 + rng() % 4; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 4; ok &= Solution().countDistinct(a,k,p) == brute(a,k,p); }
    puts(ok ? "OK 2261" : "FAIL 2261");
}
