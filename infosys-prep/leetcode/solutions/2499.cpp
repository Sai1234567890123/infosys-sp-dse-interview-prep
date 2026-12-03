// LC 2499 Minimum Total Cost to Make Arrays Unequal
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long minimumTotalCost(vector<int>& nums1, vector<int>& nums2) {
        int n = nums1.size();
        long long cost = 0;
        int bad = 0, domVal = -1, domCnt = 0;
        vector<int> freq(n + 1, 0);
        // every index with nums1[i] == nums2[i] must be touched at least once: pay i for each
        for (int i = 0; i < n; i++) {
            if (nums1[i] != nums2[i]) continue;
            cost += i; bad++;
            if (++freq[nums1[i]] > domCnt) { domCnt = freq[nums1[i]]; domVal = nums1[i]; }
        }
        // each bad index costs at least its own index once; if no value fills more than half of the
        // bad indices, they can be swapped among themselves for exactly that cost.
        // Otherwise borrow good indices (cheapest first) that hold domVal in neither array.
        for (int i = 0; i < n && 2 * domCnt > bad; i++) {
            if (nums1[i] != nums2[i] && nums1[i] != domVal && nums2[i] != domVal) {
                cost += i; bad++;
            }
        }
        return 2 * domCnt > bad ? -1 : cost;
    }
};
// ---- tests ----
long long brute(vector<int> a, vector<int>& b) {   // Dijkstra over arrangements of nums1, edge = swap(i,j) with cost i+j
    int n = a.size();
    map<vector<int>, long long> dist; priority_queue<pair<long long, vector<int>>, vector<pair<long long, vector<int>>>, greater<>> pq;
    dist[a] = 0; pq.push({0, a});
    while (!pq.empty()) {
        auto [d, v] = pq.top(); pq.pop();
        if (dist[v] != d) continue;
        bool good = true; for (int i = 0; i < n; i++) if (v[i] == b[i]) good = false;
        if (good) return d;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) {
            vector<int> w = v; swap(w[i], w[j]);
            auto it = dist.find(w);
            if (it == dist.end() || it->second > d + i + j) { dist[w] = d + i + j; pq.push({d + i + j, w}); }
        }
    }
    return -1;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, vector<int> b, long long exp) { long long r = Solution().minimumTotalCost(a, b); if (r != exp) { ok = false; cout << "got " << r << " exp " << exp << "\n"; } };
    chk({1,2,3,4,5}, {1,2,3,4,5}, 10);
    chk({2,2,2,1,3}, {1,2,2,3,3}, 10);
    chk({1,2,2}, {1,2,2}, -1);
    mt19937 rng(137);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 6; vector<int> a(n), b(n);
        int V = 1 + rng() % n;
        for (int i = 0; i < n; i++) { a[i] = 1 + rng() % V; b[i] = (rng() % 2) ? a[i] : 1 + rng() % V; }
        chk(a, b, brute(a, b));
    }
    cout << (ok ? "OK 2499" : "FAIL 2499") << "\n";
}
