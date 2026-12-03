// LC 781 Rabbits in Forest
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numRabbits(vector<int>& answers) {
        unordered_map<int, int> cnt;
        for (int a : answers) cnt[a]++;
        int total = 0;
        for (auto &[a, c] : cnt) {
            int group = a + 1;                       // a rabbit answering a lives in a colour group of size a+1
            total += (c + group - 1) / group * group;   // ceil(c / group) full groups
        }
        return total;
    }
};
// ---- tests ----
int best;
void go(const vector<int>& a, size_t i, vector<pair<int,int>>& groups) {   // groups: (answer, members so far)
    if (i == a.size()) { int t = 0; for (auto &g : groups) t += g.first + 1; best = min(best, t); return; }
    for (size_t j = 0; j < groups.size(); j++)      // index loop: recursion may grow the vector
        if (groups[j].first == a[i] && groups[j].second < a[i] + 1) { groups[j].second++; go(a, i + 1, groups); groups[j].second--; }
    groups.push_back({a[i], 1}); go(a, i + 1, groups); groups.pop_back();
}
int main() {
    bool ok = true;
    { vector<int> a{1,1,2}; ok &= Solution().numRabbits(a) == 5; }
    { vector<int> a{10,10,10}; ok &= Solution().numRabbits(a) == 11; }
    if (!ok) cout << "FAIL 781 example\n";
    mt19937 rng(59);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 7; vector<int> a(n); for (auto &x : a) x = rng() % 4;
        best = INT_MAX; vector<pair<int,int>> g; go(a, 0, g);
        if (Solution().numRabbits(a) != best) { ok = false; cout << "FAIL 781 brute\n"; }
    }
    if (ok) cout << "OK 781\n";
}
