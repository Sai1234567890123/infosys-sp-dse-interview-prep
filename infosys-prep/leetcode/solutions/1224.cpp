// LC 1224 Maximum Equal Frequency
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxEqualFreq(vector<int>& nums) {
        vector<int> cnt(100001, 0);           // cnt[v]  = occurrences of value v so far
        vector<int> freqOf(100002, 0);        // freqOf[f] = how many values occur exactly f times
        int maxf = 0, best = 0;
        for (int i = 0; i < (int)nums.size(); i++) {
            int v = nums[i];
            freqOf[cnt[v]]--;
            cnt[v]++;
            freqOf[cnt[v]]++;
            maxf = max(maxf, cnt[v]);
            int len = i + 1;
            bool ok = (maxf == 1)                                    // all distinct: drop any one
                   || (freqOf[maxf] * maxf + 1 == len)               // all equal plus one single extra
                   || (freqOf[maxf - 1] * (maxf - 1) + maxf == len && freqOf[maxf] == 1); // one value is one too many
            if (ok) best = len;
        }
        return best;
    }
};
// ---- tests ----
int brute(const vector<int>& a) {
    int best = 0;
    for (int len = 1; len <= (int)a.size(); len++)
        for (int r = 0; r < len; r++) {
            map<int,int> c; for (int i = 0; i < len; i++) if (i != r) c[a[i]]++;
            set<int> fs; for (auto& p : c) fs.insert(p.second);
            if (fs.size() <= 1) { best = len; break; }
        }
    return best;
}
int main() {
    bool ok = true;
    vector<int> a = {2,2,1,1,5,3,3,5}, b = {1,1,1,2,2,2,3,3,3,4,4,4,5};
    if (Solution().maxEqualFreq(a) != 7) { ok = false; cout << "FAIL 1224 ex1\n"; }
    if (Solution().maxEqualFreq(b) != 13) { ok = false; cout << "FAIL 1224 ex2\n"; }
    mt19937 rng(18);
    for (int t = 0; t < 500; t++) {
        int n = rng() % 10 + 2; vector<int> v(n); for (auto& x : v) x = rng() % 4 + 1;
        if (Solution().maxEqualFreq(v) != brute(v)) { ok = false; cout << "FAIL 1224 brute\n"; break; }
    }
    if (ok) cout << "OK 1224\n";
}
