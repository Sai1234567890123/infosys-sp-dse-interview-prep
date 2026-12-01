// LC 2751 Robot Collisions
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> survivedRobotsHealths(vector<int>& positions, vector<int>& healths, string directions) {
        int n = positions.size();
        vector<int> order(n);
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int a, int b) { return positions[a] < positions[b]; });
        vector<int> st;                                  // indices of right-moving robots still alive
        for (int i : order) {
            if (directions[i] == 'R') { st.push_back(i); continue; }
            // left-moving robot i fights the nearest right-moving robots to its left
            while (!st.empty() && healths[i] > 0) {
                int j = st.back();
                if (healths[j] < healths[i]) { healths[j] = 0; st.pop_back(); healths[i]--; }
                else if (healths[j] > healths[i]) { healths[i] = 0; healths[j]--; }
                else { healths[j] = 0; healths[i] = 0; st.pop_back(); }
            }
        }
        vector<int> res;
        for (int i = 0; i < n; i++) if (healths[i] > 0) res.push_back(healths[i]);   // input order
        return res;
    }
};
// ---- tests ----
vector<int> brute(vector<int> pos, vector<int> h, string d) {   // step-by-step simulation in half units
    int n = pos.size(); vector<long long> x(n); for (int i = 0; i < n; i++) x[i] = 2LL * pos[i];
    vector<bool> alive(n, true);
    for (int t = 0; t < 200; t++) {
        for (int i = 0; i < n; i++) if (alive[i]) x[i] += d[i] == 'R' ? 1 : -1;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++)
            if (alive[i] && alive[j] && x[i] == x[j]) {
                if (h[i] < h[j]) { alive[i] = false; h[j]--; }
                else if (h[i] > h[j]) { alive[j] = false; h[i]--; }
                else { alive[i] = alive[j] = false; }
            }
    }
    vector<int> r; for (int i = 0; i < n; i++) if (alive[i]) r.push_back(h[i]); return r;
}
int main() {
    bool ok = true;
    { vector<int> p{5,4,3,2,1}, h{2,17,9,15,10}; ok &= Solution().survivedRobotsHealths(p, h, "RRRRR") == vector<int>{2,17,9,15,10}; }
    { vector<int> p{3,5,2,6}, h{10,10,15,12}; ok &= Solution().survivedRobotsHealths(p, h, "RLRL") == vector<int>{14}; }
    { vector<int> p{1,2,5,6}, h{10,10,11,11}; ok &= Solution().survivedRobotsHealths(p, h, "RLRL") == vector<int>{}; }
    mt19937 rng(2751);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 7; vector<int> all(20); iota(all.begin(), all.end(), 1); shuffle(all.begin(), all.end(), rng);
        vector<int> p(all.begin(), all.begin() + n), h(n); string d;
        for (int i = 0; i < n; i++) { h[i] = 1 + rng() % 4; d += rng() % 2 ? 'R' : 'L'; }
        vector<int> h2 = h;
        if (Solution().survivedRobotsHealths(p, h2, d) != brute(p, h, d)) { ok = false; cout << "FAIL 2751 brute\n"; }
    }
    cout << (ok ? "OK 2751" : "FAIL 2751") << "\n";
}
