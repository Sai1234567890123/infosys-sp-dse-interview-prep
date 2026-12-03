// LC 1487 Making File Names Unique
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<string> getFolderNames(vector<string>& names) {
        unordered_map<string, int> nextK;      // name in use -> smallest k worth trying next
        vector<string> res;
        for (auto& name : names) {
            if (!nextK.count(name)) {          // free: use as is
                nextK[name] = 1;
                res.push_back(name);
                continue;
            }
            int k = nextK[name];
            string cand = name + "(" + to_string(k) + ")";
            while (nextK.count(cand)) {        // skip suffixes already taken
                k++;
                cand = name + "(" + to_string(k) + ")";
            }
            nextK[name] = k + 1;               // remember where to resume for this base name
            nextK[cand] = 1;                   // the new name is now taken as well
            res.push_back(cand);
        }
        return res;
    }
};
// ---- tests ----
vector<string> brute(vector<string>& names) {
    set<string> used; vector<string> res;
    for (auto& s : names) {
        string c = s;
        for (int k = 1; used.count(c); k++) c = s + "(" + to_string(k) + ")";
        used.insert(c); res.push_back(c);
    }
    return res;
}
int main() {
    bool ok = true;
    { vector<string> v{"pes","fifa","gta","pes(2019)"}; ok &= Solution().getFolderNames(v) == vector<string>{"pes","fifa","gta","pes(2019)"}; }
    { vector<string> v{"gta","gta(1)","gta","avalon"}; ok &= Solution().getFolderNames(v) == vector<string>{"gta","gta(1)","gta(2)","avalon"}; }
    { vector<string> v{"onepiece","onepiece(1)","onepiece(2)","onepiece(3)","onepiece"};
      ok &= Solution().getFolderNames(v) == vector<string>{"onepiece","onepiece(1)","onepiece(2)","onepiece(3)","onepiece(4)"}; }
    mt19937 rng(103);
    vector<string> pool{"a","a(1)","a(2)","a(1)(1)","b","a(3)","b(1)"};
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 10; vector<string> v(n); for (auto& s : v) s = pool[rng() % pool.size()];
        if (Solution().getFolderNames(v) != brute(v)) { ok = false; cout << "FAIL 1487 case\n"; }
    }
    cout << (ok ? "OK 1487" : "FAIL 1487") << "\n";
}
