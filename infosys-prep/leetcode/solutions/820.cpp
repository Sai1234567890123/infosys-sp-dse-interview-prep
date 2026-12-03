// LC 820 Short Encoding of Words
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumLengthEncoding(vector<string>& words) {
        unordered_set<string> keep(words.begin(), words.end());   // also removes duplicates
        for (auto& w : words)
            for (size_t k = 1; k < w.size(); k++)
                keep.erase(w.substr(k));       // a proper suffix of w is encoded inside "w#" for free
        int len = 0;
        for (auto& w : keep) len += w.size() + 1;   // each kept word costs its length plus '#'
        return len;
    }
};
// ---- tests ----
int brute(vector<string> w) {                  // direct definition: word not a suffix of another distinct word
    sort(w.begin(), w.end()); w.erase(unique(w.begin(), w.end()), w.end());
    int len = 0;
    for (auto& a : w) {
        bool inside = false;
        for (auto& b : w) if (b.size() > a.size() && b.compare(b.size() - a.size(), a.size(), a) == 0) inside = true;
        if (!inside) len += a.size() + 1;
    }
    return len;
}
int main() {
    bool ok = true;
    { vector<string> w{"time","me","bell"}; ok &= Solution().minimumLengthEncoding(w) == 10; }
    { vector<string> w{"t"}; ok &= Solution().minimumLengthEncoding(w) == 2; }
    mt19937 rng(73);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 8; vector<string> w(n);
        for (auto& s : w) { s.assign(1 + rng() % 4, 'a'); for (auto& c : s) c = 'a' + rng() % 2; }
        if (Solution().minimumLengthEncoding(w) != brute(w)) { ok = false; cout << "FAIL 820 case\n"; }
    }
    cout << (ok ? "OK 820" : "FAIL 820") << "\n";
}
