// LC 3076 Shortest Uncommon Substring in an Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<string> shortestSubstrings(vector<string>& arr) {
        // owners[sub] = number of different strings of arr that contain sub
        unordered_map<string, int> owners;
        for (auto& s : arr) {
            unordered_set<string> mine;                  // count each string at most once
            for (size_t i = 0; i < s.size(); i++)
                for (size_t len = 1; i + len <= s.size(); len++) mine.insert(s.substr(i, len));
            for (auto& t : mine) owners[t]++;
        }
        vector<string> ans;
        for (auto& s : arr) {
            string best;
            for (size_t len = 1; len <= s.size() && best.empty(); len++)   // shortest length first
                for (size_t i = 0; i + len <= s.size(); i++) {
                    string t = s.substr(i, len);
                    if (owners[t] == 1 && (best.empty() || t < best)) best = t;   // only s has it
                }
            ans.push_back(best);
        }
        return ans;
    }
};
// ---- tests ----
vector<string> brute(vector<string>& a) {
    int n = a.size(); vector<string> res(n);
    for (int i = 0; i < n; i++) {
        string best; bool found = false;
        for (size_t p = 0; p < a[i].size(); p++) for (size_t l = 1; p + l <= a[i].size(); l++) {
            string t = a[i].substr(p, l); bool uniq = true;
            for (int j = 0; j < n; j++) if (j != i && a[j].find(t) != string::npos) uniq = false;
            if (uniq && (!found || t.size() < best.size() || (t.size() == best.size() && t < best))) { best = t; found = true; }
        }
        res[i] = best;
    }
    return res;
}
int main() {
    bool ok = true;
    { vector<string> a{"cab","ad","bad","c"}; ok &= Solution().shortestSubstrings(a) == vector<string>{"ab","","ba",""}; }
    { vector<string> a{"abc","bcd","abcd"}; ok &= Solution().shortestSubstrings(a) == vector<string>{"","","abcd"}; }
    mt19937 rng(71);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 2 + rng() % 5; vector<string> a(n);
        for (auto& s : a) { s.assign(1 + rng() % 5, 'a'); for (auto& c : s) c = 'a' + rng() % 3; }
        if (Solution().shortestSubstrings(a) != brute(a)) { ok = false; cout << "FAIL 3076 case\n"; }
    }
    cout << (ok ? "OK 3076" : "FAIL 3076") << "\n";
}
