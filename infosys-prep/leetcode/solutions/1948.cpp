// LC 1948 Delete Duplicate Folders in System
#include <bits/stdc++.h>
using namespace std;
class Solution {
    struct Node {
        map<string, Node*> kids;   // sorted by name, so equal structures give equal keys
        int id = 0;                // id of this folder's subfolder structure (0 = empty)
    };
    unordered_map<string, int> idOf;   // structure string -> id
    vector<int> cnt{0};                // how many folders have each structure id
    int encode(Node* u) {              // post-order: children ids are known before u
        if (u->kids.empty()) return u->id = 0;
        string s;
        for (auto& [name, v] : u->kids) s += name + "(" + to_string(encode(v)) + ")";
        auto it = idOf.find(s);
        if (it == idOf.end()) { it = idOf.emplace(s, (int)cnt.size()).first; cnt.push_back(0); }
        cnt[it->second]++;
        return u->id = it->second;
    }
    void collect(Node* u, vector<string>& path, vector<vector<string>>& ans) {
        for (auto& [name, v] : u->kids) {
            if (v->id != 0 && cnt[v->id] >= 2) continue;   // duplicated non-empty folder: delete subtree
            path.push_back(name);
            ans.push_back(path);
            collect(v, path, ans);
            path.pop_back();
        }
    }
public:
    vector<vector<string>> deleteDuplicateFolder(vector<vector<string>>& paths) {
        Node* root = new Node();
        for (auto& p : paths) {                 // build the folder trie
            Node* cur = root;
            for (auto& name : p) {
                Node*& nxt = cur->kids[name];
                if (!nxt) nxt = new Node();
                cur = nxt;
            }
        }
        for (auto& [name, v] : root->kids) encode(v);   // the root itself is never compared
        vector<vector<string>> ans;
        vector<string> path;
        collect(root, path, ans);
        return ans;
    }
};
// ---- tests ----
// brute: full structure strings (no ids), compare every pair of folders
vector<vector<string>> brute(vector<vector<string>> paths) {
    set<vector<string>> all(paths.begin(), paths.end());
    function<string(const vector<string>&)> ser = [&](const vector<string>& f) {
        vector<string> parts;
        for (auto& q : all) if (q.size() == f.size() + 1 && equal(f.begin(), f.end(), q.begin())) parts.push_back(q.back() + "[" + ser(q) + "]");
        sort(parts.begin(), parts.end()); string s; for (auto& x : parts) s += x; return s;
    };
    map<vector<string>, string> S; for (auto& f : all) S[f] = ser(f);
    set<vector<string>> marked;
    for (auto& f : all) for (auto& g : all) if (f != g && !S[f].empty() && S[f] == S[g]) marked.insert(f);
    vector<vector<string>> res;
    for (auto& f : all) { bool del = false;
        for (auto& m : marked) if (m.size() <= f.size() && equal(m.begin(), m.end(), f.begin())) del = true;
        if (!del) res.push_back(f); }
    return res;
}
bool same(vector<vector<string>> a, vector<vector<string>> b) { sort(a.begin(), a.end()); sort(b.begin(), b.end()); return a == b; }
int main() {
    bool ok = true;
    { vector<vector<string>> p{{"a"},{"c"},{"d"},{"a","b"},{"c","b"},{"d","a"}};
      ok &= same(Solution().deleteDuplicateFolder(p), {{"d"},{"d","a"}}); }
    { vector<vector<string>> p{{"a"},{"c"},{"a","b"},{"c","b"},{"a","b","x"},{"a","b","x","y"},{"w"},{"w","y"}};
      ok &= same(Solution().deleteDuplicateFolder(p), {{"c"},{"c","b"},{"a"},{"a","b"}}); }
    { vector<vector<string>> p{{"a","b"},{"c","d"},{"c"},{"a"}};
      ok &= same(Solution().deleteDuplicateFolder(p), {{"c"},{"c","d"},{"a"},{"a","b"}}); }
    if (!ok) { cout << "FAIL 1948 examples\n"; return 0; }
    mt19937 rng(71);
    for (int it = 0; it < 400; it++) {
        int n = 1 + rng() % 10; vector<vector<string>> nodes{{}}; set<vector<string>> seen;
        for (int i = 0; i < n; i++) {
            auto p = nodes[rng() % nodes.size()]; p.push_back(string(1, "abc"[rng() % 3]));
            if (seen.insert(p).second) nodes.push_back(p);
        }
        vector<vector<string>> paths(nodes.begin() + 1, nodes.end()); shuffle(paths.begin(), paths.end(), rng);
        if (!same(Solution().deleteDuplicateFolder(paths), brute(paths))) { cout << "FAIL 1948 brute\n"; return 0; }
    }
    cout << "OK 1948\n";
}
