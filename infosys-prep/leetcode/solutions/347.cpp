// LC 347 Top K Frequent Elements
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
        unordered_map<int, int> freq;
        for (int x : nums) freq[x]++;
        int n = nums.size();
        vector<vector<int>> bucket(n + 1);           // bucket[f] = values that occur exactly f times
        for (auto &[x, f] : freq) bucket[f].push_back(x);
        vector<int> ans;
        for (int f = n; f >= 1 && (int)ans.size() < k; f--)   // highest frequency first
            for (int x : bucket[f]) {
                ans.push_back(x);
                if ((int)ans.size() == k) break;
            }
        return ans;
    }
};
// ---- tests ----
// valid answer: k distinct values, and none left out is more frequent than one chosen
bool valid(vector<int> a, int k, vector<int> got) {
    map<int,int> f; for (int x : a) f[x]++;
    set<int> g(got.begin(), got.end());
    if ((int)got.size() != k || (int)g.size() != k) return false;
    int minIn = INT_MAX, maxOut = 0;
    for (auto &[x, c] : f) { if (g.count(x)) minIn = min(minIn, c); else maxOut = max(maxOut, c); }
    for (int x : g) if (!f.count(x)) return false;
    return minIn >= maxOut;
}
int main() {
    bool ok = true;
    { vector<int> a{1,1,1,2,2,3}; auto r = Solution().topKFrequent(a, 2); sort(r.begin(), r.end()); ok &= r == vector<int>({1,2}); }
    { vector<int> a{1}; ok &= Solution().topKFrequent(a, 1) == vector<int>({1}); }
    mt19937 rng(347);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 15; vector<int> a(n);
        for (auto &x : a) x = (int)(rng() % 7) - 3;
        int distinct = set<int>(a.begin(), a.end()).size(), k = 1 + rng() % distinct;
        vector<int> c = a;
        if (!valid(a, k, Solution().topKFrequent(c, k))) { ok = false; cout << "FAIL 347 brute\n"; }
    }
    cout << (ok ? "OK 347" : "FAIL 347") << "\n";
}
