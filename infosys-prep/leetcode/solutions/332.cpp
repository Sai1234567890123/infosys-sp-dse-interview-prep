// LC 332 Reconstruct Itinerary
#include <bits/stdc++.h>
using namespace std;
class Solution {
    unordered_map<string, priority_queue<string, vector<string>, greater<string>>> out;   // min-heap per airport
    vector<string> route;
    void visit(const string& a) {
        auto& pq = out[a];
        while (!pq.empty()) {                  // always fly the smallest unused ticket first
            string b = pq.top(); pq.pop();
            visit(b);
        }
        route.push_back(a);                    // post-order: added when stuck (Hierholzer)
    }
public:
    vector<string> findItinerary(vector<vector<string>>& tickets) {
        out.clear(); route.clear();
        for (auto& t : tickets) out[t[0]].push(t[1]);
        visit("JFK");
        reverse(route.begin(), route.end());   // post-order is the Euler path backwards
        return route;
    }
};
// ---- tests ----
// brute: backtracking over tickets in sorted order; the first complete path is the smallest
bool bt(const string& cur, vector<vector<string>>& t, vector<bool>& used, vector<string>& path, int left) {
    if (left == 0) return true;
    for (int i = 0; i < (int)t.size(); i++) if (!used[i] && t[i][0] == cur) {
        if (i > 0 && !used[i - 1] && t[i - 1] == t[i]) continue;   // skip identical tickets
        used[i] = true; path.push_back(t[i][1]);
        if (bt(t[i][1], t, used, path, left - 1)) return true;
        used[i] = false; path.pop_back();
    }
    return false;
}
vector<string> brute(vector<vector<string>> t) {
    sort(t.begin(), t.end()); vector<bool> used(t.size(), false); vector<string> path{"JFK"};
    bt("JFK", t, used, path, t.size()); return path;
}
int main() {
    bool ok = true;
    { vector<vector<string>> t{{"MUC","LHR"},{"JFK","MUC"},{"SFO","SJC"},{"LHR","SFO"}};
      ok &= Solution().findItinerary(t) == vector<string>{"JFK","MUC","LHR","SFO","SJC"}; }
    { vector<vector<string>> t{{"JFK","SFO"},{"JFK","ATL"},{"SFO","ATL"},{"ATL","JFK"},{"ATL","SFO"}};
      ok &= Solution().findItinerary(t) == vector<string>{"JFK","ATL","JFK","SFO","ATL","SFO"}; }
    mt19937 rng(73); vector<string> ap{"JFK","AAA","BBB","CCC","DDD"};
    for (int it = 0; it < 400 && ok; it++) {
        int len = 1 + rng() % 9; string cur = "JFK"; vector<vector<string>> t;
        for (int i = 0; i < len; i++) { string nx; do nx = ap[rng() % ap.size()]; while (nx == cur); t.push_back({cur, nx}); cur = nx; }
        shuffle(t.begin(), t.end(), rng);
        if (Solution().findItinerary(t) != brute(t)) ok = false;
    }
    cout << (ok ? "OK 332" : "FAIL 332") << "\n";
}
