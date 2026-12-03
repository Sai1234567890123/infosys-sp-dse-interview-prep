// LC 1345 Jump Game IV
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minJumps(vector<int>& arr) {
        int n = arr.size();
        unordered_map<int, vector<int>> same;        // value -> all indices holding it
        for (int i = 0; i < n; i++) same[arr[i]].push_back(i);
        vector<int> dist(n, -1); dist[0] = 0;
        queue<int> q; q.push(0);
        while (!q.empty()) {
            int i = q.front(); q.pop();
            if (i == n - 1) return dist[i];
            auto it = same.find(arr[i]);
            vector<int> nxt{i - 1, i + 1};
            if (it != same.end()) {                  // jump to every equal value, once per value
                nxt.insert(nxt.end(), it->second.begin(), it->second.end());
                same.erase(it);                      // key step: these edges never need re-scanning
            }
            for (int j : nxt) if (j >= 0 && j < n && dist[j] < 0) { dist[j] = dist[i] + 1; q.push(j); }
        }
        return -1;
    }
};
// ---- tests ----
int brute(const vector<int>& a) {                   // plain BFS scanning all j each time, O(n^2)
    int n = a.size(); vector<int> d(n, -1); d[0] = 0; queue<int> q; q.push(0);
    while (!q.empty()) {
        int i = q.front(); q.pop();
        for (int j = 0; j < n; j++) if (d[j] < 0 && (abs(j - i) == 1 || (j != i && a[j] == a[i]))) { d[j] = d[i] + 1; q.push(j); }
    }
    return d[n-1];
}
int main() {
    bool ok = true;
    { vector<int> a{100,-23,-23,404,100,23,23,23,3,404}; ok &= Solution().minJumps(a) == 3; }
    { vector<int> a{7}; ok &= Solution().minJumps(a) == 0; }
    { vector<int> a{7,6,9,6,9,6,9,7}; ok &= Solution().minJumps(a) == 1; }
    if (!ok) { cout << "FAIL 1345 examples\n"; return 0; }
    mt19937 rng(43);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 15; vector<int> a(n); for (auto& x : a) x = rng() % 6;
        if (Solution().minJumps(a) != brute(a)) { cout << "FAIL 1345 brute\n"; return 0; }
    }
    cout << "OK 1345\n";
}
