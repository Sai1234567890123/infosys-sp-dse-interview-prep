// LC 659 Split Array into Consecutive Subsequences
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool isPossible(vector<int>& nums) {
        unordered_map<int, int> left, endAt;   // left[x]: unused copies of x; endAt[x]: chains ending at x
        for (int x : nums) left[x]++;
        for (int x : nums) {
            if (left[x] == 0) continue;        // already used by an earlier new chain
            left[x]--;
            if (endAt[x - 1] > 0) {            // best: extend an existing chain
                endAt[x - 1]--; endAt[x]++;
            } else if (left[x + 1] > 0 && left[x + 2] > 0) {   // else start x, x+1, x+2
                left[x + 1]--; left[x + 2]--; endAt[x + 2]++;
            } else {
                return false;                  // x cannot be placed anywhere
            }
        }
        return true;
    }
};
// ---- tests ----
bool bruteRec(const vector<int>& a, int i, vector<pair<int,int>>& ch) {   // chains as (last, length)
    if (i == (int)a.size()) { for (auto& c : ch) if (c.second < 3) return false; return true; }
    for (size_t k = 0; k < ch.size(); k++) if (ch[k].first == a[i] - 1) {   // index, since ch may reallocate
        auto save = ch[k]; ch[k] = {a[i], save.second + 1};
        if (bruteRec(a, i + 1, ch)) return true;
        ch[k] = save;
    }
    ch.push_back({a[i], 1});
    bool r = bruteRec(a, i + 1, ch);
    ch.pop_back();
    return r;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,3,3,4,5}; ok &= Solution().isPossible(a) == true; }
    { vector<int> a{1,2,3,3,4,4,5,5}; ok &= Solution().isPossible(a) == true; }
    { vector<int> a{1,2,3,4,4,5}; ok &= Solution().isPossible(a) == false; }
    mt19937 rng(16); int yes = 0;
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> a(n); int v = (int)(rng() % 5) - 2;
        for (auto& x : a) { x = v; if (rng() % 2) v++; }
        vector<pair<int,int>> ch; bool exp = bruteRec(a, 0, ch); yes += exp;
        if (Solution().isPossible(a) != exp) ok = false;
    }
    cout << (ok ? "OK 659" : "FAIL 659") << " (" << yes << " true cases)\n";
}
