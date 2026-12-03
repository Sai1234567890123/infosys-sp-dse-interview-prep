// LC 2491 Divide Players Into Teams of Equal Skill
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long dividePlayers(vector<int>& skill) {
        sort(skill.begin(), skill.end());
        int n = skill.size(), target = skill[0] + skill[n - 1];   // weakest must pair with strongest
        long long chem = 0;
        for (int i = 0, j = n - 1; i < j; i++, j--) {
            if (skill[i] + skill[j] != target) return -1;
            chem += (long long)skill[i] * skill[j];
        }
        return chem;
    }
};
// ---- tests ----
long long brute(vector<int> a) {
    // try all perfect matchings (tiny n)
    int n = a.size(); long long res = -1;
    vector<bool> used(n, false);
    function<void(int,long long,int)> go = [&](int cnt, long long acc, int tgt) {
        if (cnt == n) { res = acc; return; }
        int i = 0; while (used[i]) i++;
        used[i] = true;
        for (int j = i + 1; j < n; j++) if (!used[j] && (tgt < 0 || a[i] + a[j] == tgt)) {
            used[j] = true; go(cnt + 2, acc + (long long)a[i] * a[j], a[i] + a[j]); used[j] = false;
        }
        used[i] = false;
    };
    go(0, 0, -1);
    return res;
}
int main() {
    bool ok = true;
    { vector<int> a{3,2,5,1,3,4}; ok &= Solution().dividePlayers(a) == 22; }
    { vector<int> a{3,4}; ok &= Solution().dividePlayers(a) == 12; }
    { vector<int> a{1,1,2,3}; ok &= Solution().dividePlayers(a) == -1; }
    mt19937 rng(20);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 2 * (1 + rng() % 4); vector<int> a(n);
        int t = 2 + rng() % 6;
        for (int i = 0; i < n; i += 2) { a[i] = 1 + rng() % (t - 1); a[i + 1] = rng() % 4 ? t - a[i] : 1 + rng() % 6; }
        shuffle(a.begin(), a.end(), rng);
        if (Solution().dividePlayers(a) != brute(a)) ok = false;
    }
    cout << (ok ? "OK 2491" : "FAIL 2491") << "\n";
}
