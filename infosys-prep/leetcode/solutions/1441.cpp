// LC 1441 Build an Array With Stack Operations
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<string> buildArray(vector<int>& target, int n) {
        vector<string> ops;
        int next = 1;   // next number coming from the stream
        for (int t : target) {
            // numbers we do not want are pushed and popped right away
            while (next < t) { ops.push_back("Push"); ops.push_back("Pop"); next++; }
            ops.push_back("Push"); next++;   // keep t
        }
        return ops;   // stop reading once target is built
    }
};
// ---- tests ----
// validity check: replay the operations on the stream
bool valid(vector<int>& target, int n, vector<string>& ops) {
    vector<int> st; int next = 1;
    for (auto& o : ops) {
        if (o == "Push") { if (next > n) return false; st.push_back(next++); }
        else { if (st.empty()) return false; st.pop_back(); }
    }
    return st == target;
}
int main() {
    bool ok = true;
    vector<int> a = {1,3}, b = {1,2,3}, c = {1,2};
    if (Solution().buildArray(a, 3) != vector<string>{"Push","Push","Pop","Push"}) { ok = false; cout << "FAIL 1441 ex1\n"; }
    if (Solution().buildArray(b, 3) != vector<string>{"Push","Push","Push"}) { ok = false; cout << "FAIL 1441 ex2\n"; }
    if (Solution().buildArray(c, 4) != vector<string>{"Push","Push"}) { ok = false; cout << "FAIL 1441 ex3\n"; }
    mt19937 rng(32);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 10 + 1; vector<int> tg; for (int i = 1; i <= n; i++) if (rng() % 2) tg.push_back(i);
        if (tg.empty()) tg.push_back(n);
        auto ops = Solution().buildArray(tg, n);
        if (!valid(tg, n, ops)) { ok = false; cout << "FAIL 1441 valid\n"; }
    }
    if (ok) cout << "OK 1441\n";
}
