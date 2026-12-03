// LC 519 Random Flip Matrix
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    Solution(int m, int n) : m(m), n(n), total(m * n), rng(2024) {}
    
    vector<int> flip() {
        // virtual array of free cells [0, total); only moved entries are stored in the map
        int r = rng() % total;          // one random call per flip
        total--;
        int cell = get(r);
        swapped[r] = get(total);        // move the last free cell into the hole (Fisher-Yates step)
        return {cell / n, cell % n};
    }
    
    void reset() {
        total = m * n;
        swapped.clear();
    }
private:
    int m, n, total;
    unordered_map<int, int> swapped;   // index -> cell stored there (missing = itself)
    mt19937 rng;
    int get(int i) { auto it = swapped.find(i); return it == swapped.end() ? i : it->second; }
};
// ---- tests ----
int main() {
    bool ok = true;
    {   // example: 3x1, three flips must be distinct cells, then reset
        Solution s(3, 1); set<pair<int,int>> seen;
        for (int k = 0; k < 3; k++) { auto c = s.flip(); if (c.size() != 2 || c[0] < 0 || c[0] > 2 || c[1] != 0 || !seen.insert({c[0], c[1]}).second) ok = false; }
        s.reset(); auto c = s.flip(); if (c[0] < 0 || c[0] > 2 || c[1] != 0) ok = false;
    }
    {   // flipping every cell of a 4x5 grid returns each cell exactly once
        Solution s(4, 5);
        for (int rep = 0; rep < 3; rep++) { set<pair<int,int>> seen; for (int k = 0; k < 20; k++) { auto c = s.flip(); if (c[0] < 0 || c[0] >= 4 || c[1] < 0 || c[1] >= 5) ok = false; seen.insert({c[0], c[1]}); } if (seen.size() != 20) ok = false; s.reset(); }
    }
    {   // first flip is roughly uniform over 6 cells
        Solution s(2, 3); map<int,int> f; for (int t = 0; t < 30000; t++) { auto c = s.flip(); f[c[0]*3+c[1]]++; s.reset(); }
        for (int i = 0; i < 6; i++) if (f[i] < 4400 || f[i] > 5600) ok = false;
    }
    {   // large grid uses little memory
        Solution s(10000, 10000); set<pair<int,int>> seen; for (int k = 0; k < 1000; k++) { auto c = s.flip(); if (!seen.insert({c[0], c[1]}).second) ok = false; }
    }
    puts(ok ? "OK 519" : "FAIL 519");
}
