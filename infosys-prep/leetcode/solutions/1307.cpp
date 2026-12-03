// LC 1307 Verbal Arithmetic Puzzle
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<long long> w;          // weight of each distinct letter (sum of place values, result counted negative)
    vector<bool> lead;            // letter starts a word/result longer than 1 -> cannot be 0
    vector<long long> suf;        // suf[i] = 9 * sum of |w| for letters i.. (largest possible change)
    bool used[10] = {};
    bool dfs(int i, long long sum) {
        if (i == (int)w.size()) return sum == 0;
        if (llabs(sum) > suf[i]) return false;     // remaining letters can no longer cancel sum
        for (int d = 0; d <= 9; d++) {
            if (used[d] || (d == 0 && lead[i])) continue;
            used[d] = true;
            if (dfs(i + 1, sum + w[i] * d)) return true;
            used[d] = false;
        }
        return false;
    }
public:
    bool isSolvable(vector<string>& words, string result) {
        map<char, long long> weight;
        set<char> leading;
        auto addWord = [&](const string& s, int sign) {
            long long p = 1;
            for (int i = s.size() - 1; i >= 0; i--, p *= 10) weight[s[i]] += sign * p;
            if (s.size() > 1) leading.insert(s[0]);
        };
        for (auto &s : words) addWord(s, 1);
        addWord(result, -1);                       // equation becomes: sum of weight * digit == 0
        vector<pair<long long, char>> order;
        for (auto &[c, x] : weight) order.push_back({x, c});
        sort(order.begin(), order.end(), [](auto& a, auto& b) { return llabs(a.first) > llabs(b.first); });
        int k = order.size();
        w.assign(k, 0); lead.assign(k, false); suf.assign(k + 1, 0);
        for (int i = 0; i < k; i++) { w[i] = order[i].first; lead[i] = leading.count(order[i].second); }
        for (int i = k - 1; i >= 0; i--) suf[i] = suf[i + 1] + 9 * llabs(w[i]);   // big weights first prune most
        memset(used, 0, sizeof used);
        return dfs(0, 0);
    }
};
// ---- tests ----
bool brute(vector<string> words, string res) {
    string letters; for (auto &s : words) letters += s; letters += res;
    sort(letters.begin(), letters.end()); letters.erase(unique(letters.begin(), letters.end()), letters.end());
    int k = letters.size(); vector<int> dig(26, -1); bool used[10] = {}; bool found = false;
    function<void(int)> rec = [&](int i) {
        if (found) return;
        if (i == k) {
            auto val = [&](const string& s, bool& okk) { long long v = 0; if (s.size() > 1 && dig[s[0] - 'A'] == 0) okk = false; for (char c : s) v = v * 10 + dig[c - 'A']; return v; };
            bool okk = true; long long sum = 0; for (auto &s : words) sum += val(s, okk);
            if (okk && sum == val(res, okk) && okk) found = true;
            return;
        }
        for (int d = 0; d < 10; d++) if (!used[d]) { used[d] = true; dig[letters[i] - 'A'] = d; rec(i + 1); used[d] = false; }
    };
    rec(0);
    return found;
}
int main() {
    bool ok = true;
    { vector<string> w{"SEND","MORE"}; if (Solution().isSolvable(w, "MONEY") != true) ok = false; }
    { vector<string> w{"SIX","SEVEN","SEVEN"}; if (Solution().isSolvable(w, "TWENTY") != true) ok = false; }
    { vector<string> w{"LEET","CODE"}; if (Solution().isSolvable(w, "POINT") != false) ok = false; }
    mt19937 rng(47);
    int trues = 0;
    for (int it = 0; it < 300 && ok; it++) {
        vector<int> perm(10); iota(perm.begin(), perm.end(), 0); shuffle(perm.begin(), perm.end(), rng);
        int nl = 2 + rng() % 3;                      // letters A.. map to perm[letter]
        int nw = 2 + rng() % 2; vector<string> w(nw); long long sum = 0;
        for (auto &s : w) { int len = 1 + rng() % 2; long long v = 0; for (int j = 0; j < len; j++) { int L = rng() % nl; s += char('A' + L); v = v * 10 + perm[L]; } sum += v; }
        string res;
        if (rng() % 3) {                             // usually build the true result, adding letters for new digits
            string ds = to_string(sum);
            for (char c : ds) { int d = c - '0'; int L = find(perm.begin(), perm.end(), d) - perm.begin(); res += char('A' + L); }
        } else { int len = 1 + rng() % 3; for (int j = 0; j < len; j++) res += char('A' + rng() % (nl + 1)); }
        bool e = brute(w, res), r = Solution().isSolvable(w, res);
        trues += e;
        if (e != r) { ok = false; cout << "mismatch\n"; }
    }
    { vector<string> w{"ABCDEFG","HIJ","BCJ","AAA","IIIII"}; Solution().isSolvable(w, "JIHGFED"); }   // 10 letters, timing
    cout << (ok && trues > 20 ? "OK 1307" : "FAIL 1307") << "\n";
}
