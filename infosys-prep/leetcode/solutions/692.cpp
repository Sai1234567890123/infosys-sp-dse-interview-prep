// LC 692 Top K Frequent Words
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<string> topKFrequent(vector<string>& words, int k) {
        unordered_map<string, int> cnt;
        for (auto& w : words) cnt[w]++;
        // "a ranks before b": higher count, or same count and smaller word
        auto better = [](const pair<int,string>& a, const pair<int,string>& b) {
            return a.first != b.first ? a.first > b.first : a.second < b.second;
        };
        // heap whose top is the WORST of the kept k, so it can be evicted: O(n log k)
        priority_queue<pair<int,string>, vector<pair<int,string>>, decltype(better)> pq(better);
        for (auto& [w, c] : cnt) {
            pq.push({c, w});
            if ((int)pq.size() > k) pq.pop();
        }
        vector<string> res;
        while (!pq.empty()) { res.push_back(pq.top().second); pq.pop(); }
        reverse(res.begin(), res.end());   // popped worst-first
        return res;
    }
};
// ---- tests ----
vector<string> brute(vector<string>& w, int k) {
    map<string, int> c; for (auto& x : w) c[x]++;
    vector<pair<int,string>> v; for (auto& [s, n] : c) v.push_back({-n, s});
    sort(v.begin(), v.end()); vector<string> r; for (int i = 0; i < k; i++) r.push_back(v[i].second); return r;
}
int main() {
    bool ok = true;
    { Solution s; vector<string> w = {"i","love","leetcode","i","love","coding"}; if (s.topKFrequent(w, 2) != vector<string>{"i","love"}) { ok = false; cout << "FAIL 692 ex1\n"; } }
    { Solution s; vector<string> w = {"the","day","is","sunny","the","the","the","sunny","is","is"};
      if (s.topKFrequent(w, 4) != vector<string>{"the","is","sunny","day"}) { ok = false; cout << "FAIL 692 ex2\n"; } }
    mt19937 rng(692);
    for (int it = 0; it < 500 && ok; it++) {
        int n = rng() % 15 + 1; vector<string> w(n);
        for (auto& x : w) { int l = rng() % 2 + 1; for (int i = 0; i < l; i++) x += char('a' + rng() % 3); }
        set<string> d(w.begin(), w.end()); int k = rng() % d.size() + 1;
        Solution s; if (s.topKFrequent(w, k) != brute(w, k)) { ok = false; cout << "FAIL 692 brute\n"; }
    }
    if (ok) cout << "OK 692\n";
}
