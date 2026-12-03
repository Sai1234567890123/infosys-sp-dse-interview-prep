// LC 17 Letter Combinations of a Phone Number
#include <bits/stdc++.h>
using namespace std;
class Solution {
    const vector<string> keys{"", "", "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"};
    void build(const string& digits, int i, string& cur, vector<string>& out) {
        if (i == (int)digits.size()) { out.push_back(cur); return; }   // one full combination
        for (char c : keys[digits[i] - '0']) {
            cur.push_back(c);                        // choose a letter for digit i
            build(digits, i + 1, cur, out);
            cur.pop_back();                          // undo the choice
        }
    }
public:
    vector<string> letterCombinations(string digits) {
        vector<string> out;
        if (digits.empty()) return out;              // empty input -> empty list, not [""]
        string cur;
        build(digits, 0, cur, out);
        return out;
    }
};
// ---- tests ----
vector<string> brute(const string& d) {             // iterative cartesian product
    const vector<string> keys{"", "", "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"};
    if (d.empty()) return {};
    vector<string> cur{""};
    for (char c : d) { vector<string> nx; for (auto& s : cur) for (char ch : keys[c - '0']) nx.push_back(s + ch); cur = nx; }
    return cur;
}
bool same(vector<string> a, vector<string> b) { sort(a.begin(), a.end()); sort(b.begin(), b.end()); return a == b; }
int main() {
    bool ok = true;
    ok &= same(Solution().letterCombinations("23"), {"ad","ae","af","bd","be","bf","cd","ce","cf"});
    ok &= Solution().letterCombinations("").empty();
    ok &= same(Solution().letterCombinations("2"), {"a","b","c"});
    if (!ok) { cout << "FAIL 17 examples\n"; return 0; }
    mt19937 rng(83);
    for (int it = 0; it < 300; it++) {
        int L = rng() % 5; string d; for (int i = 0; i < L; i++) d += char('2' + rng() % 8);
        if (!same(Solution().letterCombinations(d), brute(d))) { cout << "FAIL 17 brute\n"; return 0; }
    }
    cout << "OK 17\n";
}
