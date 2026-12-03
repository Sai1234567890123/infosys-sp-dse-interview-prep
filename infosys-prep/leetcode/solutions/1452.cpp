// LC 1452 People Whose List of Favorite Companies Is Not a Subset of Another List
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> peopleIndexes(vector<vector<string>>& favoriteCompanies) {
        int n = favoriteCompanies.size();
        unordered_map<string, int> id;                 // company name -> small integer
        vector<vector<int>> lists(n);
        for (int i = 0; i < n; i++) {
            for (auto& c : favoriteCompanies[i]) {
                if (!id.count(c)) { int next = id.size(); id[c] = next; }
                lists[i].push_back(id[c]);
            }
            sort(lists[i].begin(), lists[i].end());    // sorted lists allow a linear subset test
        }
        vector<int> res;
        for (int i = 0; i < n; i++) {
            bool covered = false;
            for (int j = 0; j < n && !covered; j++)
                if (j != i && lists[j].size() > lists[i].size() &&   // lists are distinct, so a superset is longer
                    includes(lists[j].begin(), lists[j].end(), lists[i].begin(), lists[i].end()))
                    covered = true;
            if (!covered) res.push_back(i);
        }
        return res;
    }
};
// ---- tests ----
vector<int> brute(vector<vector<string>>& f) {
    int n = f.size(); vector<int> res;
    for (int i = 0; i < n; i++) {
        bool cov = false;
        for (int j = 0; j < n; j++) if (j != i) {
            set<string> s(f[j].begin(), f[j].end()); bool all = true;
            for (auto& c : f[i]) if (!s.count(c)) all = false;
            if (all) cov = true;
        }
        if (!cov) res.push_back(i);
    }
    return res;
}
int main() {
    bool ok = true;
    { vector<vector<string>> f{{"leetcode","google","facebook"},{"google","microsoft"},{"google","facebook"},{"google"},{"amazon"}};
      ok &= Solution().peopleIndexes(f) == vector<int>{0,1,4}; }
    { vector<vector<string>> f{{"leetcode","google","facebook"},{"leetcode","amazon"},{"facebook","google"}};
      ok &= Solution().peopleIndexes(f) == vector<int>{0,1}; }
    { vector<vector<string>> f{{"leetcode"},{"google"},{"facebook"},{"amazon"}};
      ok &= Solution().peopleIndexes(f) == vector<int>{0,1,2,3}; }
    mt19937 rng(83);
    vector<string> names{"a","b","c","d","e"};
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 6; set<vector<string>> seen; vector<vector<string>> f;
        for (int t = 0; t < 50 && (int)f.size() < n; t++) {
            vector<string> l; for (auto& s : names) if (rng() % 2) l.push_back(s);
            if (l.empty() || seen.count(l)) continue;
            seen.insert(l); shuffle(l.begin(), l.end(), rng); f.push_back(l);
        }
        if (Solution().peopleIndexes(f) != brute(f)) { ok = false; cout << "FAIL 1452 case\n"; }
    }
    cout << (ok ? "OK 1452" : "FAIL 1452") << "\n";
}
