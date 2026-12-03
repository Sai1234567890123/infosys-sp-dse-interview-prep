// LC 721 Accounts Merge
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<int> parent;
    int find(int x) { return parent[x] == x ? x : parent[x] = find(parent[x]); }   // path compression
public:
    vector<vector<string>> accountsMerge(vector<vector<string>>& accounts) {
        int n = accounts.size();
        parent.resize(n);
        iota(parent.begin(), parent.end(), 0);
        unordered_map<string, int> owner;                 // email -> first account that had it
        for (int i = 0; i < n; i++)
            for (size_t j = 1; j < accounts[i].size(); j++) {
                auto it = owner.find(accounts[i][j]);
                if (it == owner.end()) owner[accounts[i][j]] = i;
                else parent[find(i)] = find(it->second);  // shared email: same person
            }
        map<int, set<string>> emails;                     // root account -> all its emails, sorted
        for (auto &[email, i] : owner) emails[find(i)].insert(email);
        vector<vector<string>> res;
        for (auto &[root, s] : emails) {
            vector<string> acc{accounts[root][0]};        // name
            acc.insert(acc.end(), s.begin(), s.end());
            res.push_back(acc);
        }
        return res;
    }
};
// ---- tests ----
vector<vector<string>> brute(const vector<vector<string>>& acc) {
    vector<pair<string, set<string>>> g;
    for (auto &a : acc) g.push_back({a[0], set<string>(a.begin() + 1, a.end())});
    bool changed = true;
    while (changed) {                                     // merge any two groups that share an email
        changed = false;
        for (size_t i = 0; i < g.size() && !changed; i++) for (size_t j = i + 1; j < g.size() && !changed; j++) {
            bool share = false; for (auto &e : g[j].second) if (g[i].second.count(e)) share = true;
            if (share) { g[i].second.insert(g[j].second.begin(), g[j].second.end()); g.erase(g.begin() + j); changed = true; }
        }
    }
    vector<vector<string>> r;
    for (auto &p : g) { vector<string> v{p.first}; v.insert(v.end(), p.second.begin(), p.second.end()); r.push_back(v); }
    sort(r.begin(), r.end()); return r;
}
vector<vector<string>> sorted(vector<vector<string>> v) { sort(v.begin(), v.end()); return v; }
int main() {
    bool ok = true;
    { vector<vector<string>> a{{"John","johnsmith@mail.com","john_newyork@mail.com"},{"John","johnsmith@mail.com","john00@mail.com"},{"Mary","mary@mail.com"},{"John","johnnybravo@mail.com"}};
      ok &= sorted(Solution().accountsMerge(a)) == sorted({{"John","john00@mail.com","john_newyork@mail.com","johnsmith@mail.com"},{"Mary","mary@mail.com"},{"John","johnnybravo@mail.com"}}); }
    { vector<vector<string>> a{{"Gabe","Gabe0@m.co","Gabe3@m.co","Gabe1@m.co"},{"Kevin","Kevin3@m.co","Kevin5@m.co","Kevin0@m.co"},{"Ethan","Ethan5@m.co","Ethan4@m.co","Ethan0@m.co"},{"Hanzo","Hanzo3@m.co","Hanzo1@m.co","Hanzo0@m.co"},{"Fern","Fern5@m.co","Fern1@m.co","Fern0@m.co"}};
      ok &= sorted(Solution().accountsMerge(a)) == sorted({{"Ethan","Ethan0@m.co","Ethan4@m.co","Ethan5@m.co"},{"Gabe","Gabe0@m.co","Gabe1@m.co","Gabe3@m.co"},{"Hanzo","Hanzo0@m.co","Hanzo1@m.co","Hanzo3@m.co"},{"Kevin","Kevin0@m.co","Kevin3@m.co","Kevin5@m.co"},{"Fern","Fern0@m.co","Fern1@m.co","Fern5@m.co"}}); }
    if (!ok) cout << "FAIL 721 example\n";
    mt19937 rng(103);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 7; vector<vector<string>> a(n);
        for (auto &v : a) {                              // name is fixed per person: email "pX_k" belongs to person X
            int person = rng() % 3; v.push_back("N" + to_string(person));
            int cnt = 1 + rng() % 3; set<string> used;
            for (int c = 0; c < cnt; c++) { string e = "p" + to_string(person) + "_" + to_string(rng() % 4) + "@m.co"; if (used.insert(e).second) v.push_back(e); }
        }
        if (sorted(Solution().accountsMerge(a)) != brute(a)) { ok = false; cout << "FAIL 721 brute\n"; }
    }
    if (ok) cout << "OK 721\n";
}
