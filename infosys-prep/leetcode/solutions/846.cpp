// LC 846 Hand of Straights
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool isNStraightHand(vector<int>& hand, int groupSize) {
        if (hand.size() % groupSize) return false;
        map<int, int> cnt;                       // sorted counts
        for (int x : hand) cnt[x]++;
        for (auto& [x, c] : cnt) {
            if (c == 0) continue;
            int need = c;                        // the smallest card left must start 'need' groups
            for (int v = x; v < x + groupSize; v++) {
                auto it = cnt.find(v);
                if (it == cnt.end() || it->second < need) return false;
                it->second -= need;
            }
        }
        return true;
    }
};
// ---- tests ----
map<multiset<int>, bool> memo;
bool brute(multiset<int> s, int k) { // try every value as the start of a group
    if (s.empty()) return true;
    auto f = memo.find(s); if (f != memo.end()) return f->second;
    bool res = false;
    for (int x : set<int>(s.begin(), s.end())) {
        multiset<int> t = s; bool good = true;
        for (int v = x; v < x + k; v++) { auto it = t.find(v); if (it == t.end()) { good = false; break; } t.erase(it); }
        if (good && brute(t, k)) { res = true; break; }
    }
    return memo[s] = res;
}
int main() {
    bool ok = true;
    vector<vector<int>> in = {{1,2,3,6,2,3,4,7,8},{1,2,3,4,5}}; vector<int> gs = {3,4}; vector<bool> out = {true,false};
    for (int i = 0; i < 2; i++) if (Solution().isNStraightHand(in[i], gs[i]) != out[i]) { ok = false; cout << "FAIL 846 ex" << i + 1 << "\n"; }
    mt19937 rng(25);
    for (int it = 0; it < 500 && ok; it++) {
        int n = rng() % 9 + 1, k = rng() % 3 + 1; vector<int> a(n); for (auto& x : a) x = rng() % 5;
        memo.clear();
        bool e = n % k == 0 && brute(multiset<int>(a.begin(), a.end()), k);
        if (Solution().isNStraightHand(a, k) != e) { ok = false; cout << "FAIL 846 brute\n"; }
    }
    if (ok) cout << "OK 846\n";
}
