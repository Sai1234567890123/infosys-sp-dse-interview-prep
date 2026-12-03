// LC 1642 Furthest Building You Can Reach
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int furthestBuilding(vector<int>& heights, int bricks, int ladders) {
        priority_queue<int, vector<int>, greater<int>> ladderClimbs;   // min-heap of climbs given ladders
        for (int i = 0; i + 1 < (int)heights.size(); i++) {
            int d = heights[i + 1] - heights[i];
            if (d <= 0) continue;
            ladderClimbs.push(d);                       // tentatively use a ladder
            if ((int)ladderClimbs.size() > ladders) {   // too many: the smallest climb pays with bricks
                bricks -= ladderClimbs.top(); ladderClimbs.pop();
                if (bricks < 0) return i;
            }
        }
        return heights.size() - 1;
    }
};
// ---- tests ----
int brute(vector<int>& h, int bricks, int ladders) { // can we reach j? ladders on the largest climbs
    int best = 0;
    for (int j = 1; j < (int)h.size(); j++) { vector<int> c; for (int i = 0; i < j; i++) if (h[i + 1] > h[i]) c.push_back(h[i + 1] - h[i]);
        sort(c.rbegin(), c.rend()); long long s = 0; for (size_t i = ladders; i < c.size(); i++) s += c[i];
        if (s <= bricks) best = j; else break; }
    return best;
}
int main() {
    bool ok = true;
    vector<vector<int>> h = {{4,2,7,6,9,14,12},{4,12,2,7,3,18,20,3,19},{14,3,19,3}}; vector<int> b = {5,10,17}, l = {1,2,0}, out = {4,7,3};
    for (int i = 0; i < 3; i++) if (Solution().furthestBuilding(h[i], b[i], l[i]) != out[i]) { ok = false; cout << "FAIL 1642 ex" << i + 1 << "\n"; }
    mt19937 rng(30);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 10 + 1; vector<int> a(n); for (auto& x : a) x = rng() % 15 + 1; int br = rng() % 20, ld = rng() % 3;
        if (Solution().furthestBuilding(a, br, ld) != brute(a, br, ld)) { ok = false; cout << "FAIL 1642 brute\n"; }
    }
    if (ok) cout << "OK 1642\n";
}
