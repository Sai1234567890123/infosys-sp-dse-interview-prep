// LC 30 Substring with Concatenation of All Words
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> findSubstring(string s, vector<string>& words) {
        int n = s.size(), w = words[0].size(), m = words.size();
        unordered_map<string, int> need;
        for (auto& x : words) need[x]++;
        vector<int> ans;
        for (int off = 0; off < w; off++) {        // windows aligned to word boundaries off, off+w, ...
            unordered_map<string, int> have;
            int l = off, cnt = 0;                   // window = s[l, r), cnt words inside
            for (int r = off; r + w <= n; r += w) {
                string word = s.substr(r, w);
                if (!need.count(word)) { have.clear(); cnt = 0; l = r + w; continue; }   // bad word: restart after it
                have[word]++; cnt++;
                while (have[word] > need[word]) {   // too many copies: drop words from the left
                    have[s.substr(l, w)]--; l += w; cnt--;
                }
                if (cnt == m) {                     // exactly all words
                    ans.push_back(l);
                    have[s.substr(l, w)]--; l += w; cnt--;   // slide one word forward
                }
            }
        }
        return ans;
    }
};
// ---- tests ----
vector<int> brute(string s, vector<string> words) {
    int w = words[0].size(), m = words.size(); sort(words.begin(), words.end()); vector<int> r;
    for (int i = 0; i + w * m <= (int)s.size(); i++) {
        vector<string> parts; for (int k = 0; k < m; k++) parts.push_back(s.substr(i + k * w, w));
        sort(parts.begin(), parts.end()); if (parts == words) r.push_back(i);
    }
    return r;
}
vector<int> sorted(vector<int> v) { sort(v.begin(), v.end()); return v; }
int main() {
    bool ok = true;
    { vector<string> w{"foo","bar"}; ok &= sorted(Solution().findSubstring("barfoothefoobarman", w)) == vector<int>{0,9}; }
    { vector<string> w{"word","good","best","word"}; ok &= Solution().findSubstring("wordgoodgoodgoodbestword", w).empty(); }
    { vector<string> w{"bar","foo","the"}; ok &= sorted(Solution().findSubstring("barfoofoobarthefoobarman", w)) == vector<int>{6,9,12}; }
    mt19937 rng(79);
    for (int it = 0; it < 600 && ok; it++) {
        int n = 1 + rng() % 16, w = 1 + rng() % 3, m = 1 + rng() % 4; string s;
        for (int i = 0; i < n; i++) s += char('a' + rng() % 2);
        vector<string> words(m); for (auto& x : words) { for (int i = 0; i < w; i++) x += char('a' + rng() % 2); }
        if (sorted(Solution().findSubstring(s, words)) != brute(s, words)) ok = false;
    }
    cout << (ok ? "OK 30" : "FAIL 30") << "\n";
}
