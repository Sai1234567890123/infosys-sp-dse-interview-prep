// LC 3092 Most Frequent IDs
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<long long> mostFrequentIDs(vector<int>& nums, vector<int>& freq) {
        unordered_map<int, long long> cnt;            // id -> current count
        priority_queue<pair<long long,int>> pq;       // (count, id), may hold stale entries
        vector<long long> ans;
        for (int i = 0; i < (int)nums.size(); i++) {
            cnt[nums[i]] += freq[i];
            pq.push({cnt[nums[i]], nums[i]});
            // lazy deletion: pop tops whose count is out of date
            while (!pq.empty() && cnt[pq.top().second] != pq.top().first) pq.pop();
            ans.push_back(pq.empty() ? 0 : pq.top().first);
        }
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{2,3,2,1}, f{3,2,-3,1}; ok &= Solution().mostFrequentIDs(a, f) == vector<long long>{3,3,2,2}; }
    { vector<int> a{5,5,3}, f{2,-2,1}; ok &= Solution().mostFrequentIDs(a, f) == vector<long long>{2,0,1}; }
    mt19937 rng(8);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 15; vector<int> a, f; map<int,long long> c; vector<long long> exp;
        for (int i = 0; i < n; i++) {
            int id = 1 + rng() % 4; int fr;
            if (c[id] > 0 && rng() % 2) fr = -(int)(1 + rng() % c[id]); else fr = 1 + rng() % 5;
            a.push_back(id); f.push_back(fr); c[id] += fr;
            long long mx = 0; for (auto &p : c) mx = max(mx, p.second); exp.push_back(mx);
        }
        if (Solution().mostFrequentIDs(a, f) != exp) ok = false;
    }
    cout << (ok ? "OK 3092" : "FAIL 3092") << "\n";
}
