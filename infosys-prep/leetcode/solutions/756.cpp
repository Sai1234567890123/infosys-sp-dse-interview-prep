// LC 756 Pyramid Transition Matrix
#include <bits/stdc++.h>
using namespace std;
class Solution {
    int tops[6][6];                      // tops[x][y] = bitmask of letters allowed on top of (x, y)
    unordered_set<string> failed;        // rows already proven impossible
    bool solve(const string& row) {
        if (row.size() == 1) return true;
        if (failed.count(row)) return false;
        string next;
        if (build(row, 0, next)) return true;
        failed.insert(row);
        return false;
    }
    // choose next[i] one position at a time, then recurse on the finished row
    bool build(const string& row, int i, string& next) {
        if (i + 1 == (int)row.size()) return solve(next);
        int mask = tops[row[i] - 'A'][row[i + 1] - 'A'];
        for (int c = 0; c < 6; c++) {
            if (!(mask >> c & 1)) continue;
            next.push_back('A' + c);
            if (build(row, i + 1, next)) return true;
            next.pop_back();
        }
        return false;                    // some pair has no allowed top -> dead end
    }
public:
    bool pyramidTransition(string bottom, vector<string>& allowed) {
        memset(tops, 0, sizeof tops);
        failed.clear();
        for (auto& a : allowed) tops[a[0] - 'A'][a[1] - 'A'] |= 1 << (a[2] - 'A');
        return solve(bottom);
    }
};
// ---- tests ----
bool brute(const string& row, const vector<string>& allowed) {   // generate every possible next row, no memo
    if (row.size() == 1) return true;
    vector<string> cur{""};
    for (size_t i = 0; i + 1 < row.size(); i++) {
        vector<string> nxt;
        for (auto& p : cur) for (auto& a : allowed) if (a[0] == row[i] && a[1] == row[i + 1]) nxt.push_back(p + a[2]);
        cur = nxt;
    }
    for (auto& r : cur) if (brute(r, allowed)) return true;
    return false;
}
int main() {
    bool ok = true;
    { vector<string> a{"BCC","CDE","CEA","FFF"}; ok &= Solution().pyramidTransition("BCD", a) == true; }
    { vector<string> a{"AAB","AAC","BCD","BBE","DEF"}; ok &= Solution().pyramidTransition("AAAA", a) == false; }
    mt19937 rng(14);
    for (int it = 0; it < 300 && ok; it++) {
        int L = 2 + rng() % 4, alpha = 2 + rng() % 3;
        string b(L, 'A'); for (auto& c : b) c = 'A' + rng() % alpha;
        vector<string> a;
        for (int x = 0; x < alpha; x++) for (int y = 0; y < alpha; y++) for (int z = 0; z < alpha; z++)
            if (rng() % 3 == 0) a.push_back(string{char('A' + x), char('A' + y), char('A' + z)});
        if (Solution().pyramidTransition(b, a) != brute(b, a)) ok = false;
    }
    cout << (ok ? "OK 756" : "FAIL 756") << "\n";
}
