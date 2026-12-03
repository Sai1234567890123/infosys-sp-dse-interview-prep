// LC 841 Keys and Rooms
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool canVisitAllRooms(vector<vector<int>>& rooms) {
        int n = rooms.size(), visited = 0;
        vector<bool> seen(n, false);
        stack<int> st;
        st.push(0); seen[0] = true;
        while (!st.empty()) {                     // DFS: a key is an edge to that room
            int u = st.top(); st.pop(); visited++;
            for (int k : rooms[u])
                if (!seen[k]) { seen[k] = true; st.push(k); }
        }
        return visited == n;
    }
};
// ---- tests ----
bool brute(const vector<vector<int>>& r) {
    int n = r.size(); vector<bool> open(n, false); open[0] = true; bool ch = true;
    while (ch) { ch = false; for (int i = 0; i < n; i++) if (open[i]) for (int k : r[i]) if (!open[k]) { open[k] = true; ch = true; } }
    return count(open.begin(), open.end(), true) == n;
}
int main() {
    Solution sol; bool ok = true;
    vector<vector<int>> a = {{1},{2},{3},{}}, b = {{1,3},{3,0,1},{2},{0}};
    ok &= sol.canVisitAllRooms(a) == true;
    ok &= sol.canVisitAllRooms(b) == false;
    mt19937 rng(101);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 6 + 2; vector<vector<int>> r(n);
        for (auto& x : r) { set<int> s; int m = rng() % 3; for (int i = 0; i < m; i++) s.insert(rng() % n); x.assign(s.begin(), s.end()); }
        if (sol.canVisitAllRooms(r) != brute(r)) ok = false;
    }
    puts(ok ? "OK 841" : "FAIL 841");
}
