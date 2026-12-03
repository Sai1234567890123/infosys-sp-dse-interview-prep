// LC 2003 Smallest Missing Genetic Value in Each Subtree
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> smallestMissingValueSubtree(vector<int>& parents, vector<int>& nums) {
        int n = parents.size();
        vector<int> ans(n, 1);                         // any subtree without value 1 misses 1
        int start = find(nums.begin(), nums.end(), 1) - nums.begin();
        if (start == n) return ans;
        vector<vector<int>> ch(n);
        for (int i = 1; i < n; i++) ch[parents[i]].push_back(i);
        vector<char> seenVal(100002, 0), visited(n, 0);
        int miss = 1;
        // only the path from the node holding 1 up to the root can have answer > 1
        for (int u = start; u != -1; u = parents[u]) {
            vector<int> st{u};                         // add the not-yet-visited part of u's subtree
            while (!st.empty()) {
                int x = st.back(); st.pop_back();
                if (visited[x]) continue;              // child subtree on the path was already added
                visited[x] = 1; seenVal[nums[x]] = 1;
                for (int c : ch[x]) if (!visited[c]) st.push_back(c);
            }
            while (seenVal[miss]) miss++;              // answer only grows going up, so pointer moves forward
            ans[u] = miss;
        }
        return ans;
    }
};
// ---- tests ----
vector<int> brute(vector<int>& p, vector<int>& nums) {
    int n = p.size(); vector<set<int>> s(n);
    for (int i = 0; i < n; i++) for (int u = i; u != -1; u = p[u]) s[u].insert(nums[i]);
    vector<int> r(n); for (int i = 0; i < n; i++) { int m = 1; while (s[i].count(m)) m++; r[i] = m; } return r;
}
int main() {
    bool ok = true;
    { vector<int> p{-1,0,0,2}, v{1,2,3,4}; ok &= Solution().smallestMissingValueSubtree(p, v) == vector<int>({5,1,1,1}); }
    { vector<int> p{-1,0,1,0,3,3}, v{5,4,6,2,1,3}; ok &= Solution().smallestMissingValueSubtree(p, v) == vector<int>({7,1,1,4,2,1}); }
    { vector<int> p{-1,2,3,0,2,4,1}, v{2,3,4,5,6,7,8}; ok &= Solution().smallestMissingValueSubtree(p, v) == vector<int>({1,1,1,1,1,1,1}); }
    if (!ok) { cout << "FAIL 2003 examples\n"; return 0; }
    mt19937 rng(5);
    for (int it = 0; it < 400; it++) {
        int n = 2 + rng() % 10; vector<int> p(n); p[0] = -1; for (int i = 1; i < n; i++) p[i] = rng() % i;
        // relabel so parents are not always smaller
        vector<int> perm(n); iota(perm.begin(), perm.end(), 0); shuffle(perm.begin() + 1, perm.end(), rng);
        vector<int> q(n); for (int i = 0; i < n; i++) q[perm[i]] = (p[i] == -1 ? -1 : perm[p[i]]);
        vector<int> vals(n + 3); iota(vals.begin(), vals.end(), 1); shuffle(vals.begin(), vals.end(), rng); vals.resize(n);
        if (Solution().smallestMissingValueSubtree(q, vals) != brute(q, vals)) { cout << "FAIL 2003 brute\n"; return 0; }
    }
    cout << "OK 2003\n";
}
