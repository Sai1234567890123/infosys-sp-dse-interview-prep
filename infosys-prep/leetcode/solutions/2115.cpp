// LC 2115 Find All Possible Recipes from Given Supplies
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<string> findAllRecipes(vector<string>& recipes, vector<vector<string>>& ingredients, vector<string>& supplies) {
        int n = recipes.size();
        unordered_map<string, vector<int>> usedBy;   // ingredient -> recipes that need it
        vector<int> missing(n);                       // in-degree: ingredients not yet available
        for (int i = 0; i < n; i++) {
            missing[i] = ingredients[i].size();
            for (auto& ing : ingredients[i]) usedBy[ing].push_back(i);
        }
        queue<string> q;                              // available items (Kahn's algorithm)
        for (auto& s : supplies) q.push(s);
        vector<string> res;
        while (!q.empty()) {
            string item = q.front(); q.pop();
            auto it = usedBy.find(item);
            if (it == usedBy.end()) continue;
            for (int r : it->second)
                if (--missing[r] == 0) {              // all ingredients ready: recipe can be made
                    res.push_back(recipes[r]);
                    q.push(recipes[r]);               // and it becomes an ingredient itself
                }
        }
        return res;                                   // recipes in a cycle never reach 0
    }
};
// ---- tests ----
vector<string> brute(const vector<string>& rec, const vector<vector<string>>& ing, const vector<string>& sup) {
    set<string> have(sup.begin(), sup.end()); bool ch = true;
    while (ch) { ch = false; for (size_t i = 0; i < rec.size(); i++) if (!have.count(rec[i])) { bool g = true; for (auto& x : ing[i]) if (!have.count(x)) g = false; if (g) { have.insert(rec[i]); ch = true; } } }
    vector<string> r; for (auto& x : rec) if (have.count(x)) r.push_back(x); return r;
}
int main() {
    bool ok = true;
    auto srt = [](vector<string> v) { sort(v.begin(), v.end()); return v; };
    { vector<string> r{"bread"}, s{"yeast","flour","corn"}; vector<vector<string>> g{{"yeast","flour"}}; ok &= srt(Solution().findAllRecipes(r, g, s)) == srt({"bread"}); }
    { vector<string> r{"bread","sandwich"}, s{"yeast","flour","meat"}; vector<vector<string>> g{{"yeast","flour"},{"bread","meat"}}; ok &= srt(Solution().findAllRecipes(r, g, s)) == srt({"bread","sandwich"}); }
    { vector<string> r{"bread","sandwich","burger"}, s{"yeast","flour","meat"}; vector<vector<string>> g{{"yeast","flour"},{"bread","meat"},{"sandwich","meat","bread"}}; ok &= srt(Solution().findAllRecipes(r, g, s)) == srt({"bread","sandwich","burger"}); }
    if (!ok) { cout << "FAIL 2115 examples\n"; return 0; }
    mt19937 rng(163);
    for (int it = 0; it < 500; it++) {
        // names r0..r5 for recipes, s0..s4 for basic items (some supplied, some not)
        int n = 1 + rng() % 6; vector<string> rec, sup; vector<vector<string>> ing(n);
        for (int i = 0; i < n; i++) rec.push_back("r" + to_string(i));
        for (int j = 0; j < 5; j++) if (rng() % 3) sup.push_back("s" + to_string(j));
        if (sup.empty()) sup.push_back("s0");
        for (int i = 0; i < n; i++) {
            set<string> st; int k = 1 + rng() % 3;
            while ((int)st.size() < k) { if (rng() % 2) st.insert("r" + to_string(rng() % n)); else st.insert("s" + to_string(rng() % 5)); }
            st.erase(rec[i]); if (st.empty()) st.insert("s0");
            ing[i].assign(st.begin(), st.end());
        }
        if (srt(Solution().findAllRecipes(rec, ing, sup)) != srt(brute(rec, ing, sup))) { ok = false; break; }
    }
    cout << (ok ? "OK 2115" : "FAIL 2115 brute") << "\n";
}
