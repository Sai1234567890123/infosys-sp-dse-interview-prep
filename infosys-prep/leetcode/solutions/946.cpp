// LC 946 Validate Stack Sequences
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool validateStackSequences(vector<int>& pushed, vector<int>& popped) {
        vector<int> st;
        size_t j = 0;  // next value we must pop
        for (int x : pushed) {
            st.push_back(x);
            // pop greedily whenever the top is the next value to pop: waiting never helps
            while (!st.empty() && j < popped.size() && st.back() == popped[j]) { st.pop_back(); j++; }
        }
        return st.empty();
    }
};
// ---- tests ----
bool brute(vector<int>& pu, vector<int>& po, size_t i, size_t j, vector<int>& st) {
    if (j == po.size()) return true;
    if (!st.empty() && st.back() == po[j]) { int t = st.back(); st.pop_back(); bool r = brute(pu, po, i, j + 1, st); st.push_back(t); if (r) return true; }
    if (i < pu.size()) { st.push_back(pu[i]); bool r = brute(pu, po, i + 1, j, st); st.pop_back(); if (r) return true; }
    return false;
}
int main() {
    bool ok = true;
    vector<int> a = {1,2,3,4,5}, b = {4,5,3,2,1}, c = {4,3,5,1,2};
    if (Solution().validateStackSequences(a, b) != true) { ok = false; cout << "FAIL 946 ex1\n"; }
    if (Solution().validateStackSequences(a, c) != false) { ok = false; cout << "FAIL 946 ex2\n"; }
    mt19937 rng(10);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 7 + 1; vector<int> pu(n); iota(pu.begin(), pu.end(), 0); shuffle(pu.begin(), pu.end(), rng);
        vector<int> po = pu; shuffle(po.begin(), po.end(), rng); vector<int> st;
        if (brute(pu, po, 0, 0, st) != Solution().validateStackSequences(pu, po)) { ok = false; cout << "FAIL 946 brute\n"; }
    }
    if (ok) cout << "OK 946\n";
}
