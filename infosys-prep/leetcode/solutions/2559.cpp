// LC 2559 Count Vowel Strings in Ranges
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> vowelStrings(vector<string>& words, vector<vector<int>>& queries) {
        auto isV = [](char c) { return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u'; };
        int n = words.size();
        vector<int> pre(n + 1, 0);            // pre[i] = good words among words[0..i-1]
        for (int i = 0; i < n; i++)
            pre[i + 1] = pre[i] + (isV(words[i].front()) && isV(words[i].back()));
        vector<int> ans;
        for (auto& q : queries) ans.push_back(pre[q[1] + 1] - pre[q[0]]); // count in [l, r]
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    vector<string> w1 = {"aba","bcb","ece","aa","e"}, w2 = {"a","e","i"};
    vector<vector<int>> q1 = {{0,2},{1,4},{1,1}}, q2 = {{0,2},{0,1},{2,2}};
    if (Solution().vowelStrings(w1, q1) != vector<int>{2,3,0}) { ok = false; cout << "FAIL 2559 ex1\n"; }
    if (Solution().vowelStrings(w2, q2) != vector<int>{3,2,1}) { ok = false; cout << "FAIL 2559 ex2\n"; }
    if (ok) cout << "OK 2559\n";
}
