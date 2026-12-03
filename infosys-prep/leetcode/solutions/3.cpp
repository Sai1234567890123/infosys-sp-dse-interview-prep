// LC 3 Longest Substring Without Repeating Characters
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        vector<int> last(256, -1);   // last index where each character was seen
        int best = 0, left = 0;      // window is s[left..right]
        for (int right = 0; right < (int)s.size(); right++) {
            unsigned char c = s[right];
            if (last[c] >= left) left = last[c] + 1;   // repeat inside window: jump past it
            last[c] = right;
            best = max(best, right - left + 1);
        }
        return best;
    }
};
// ---- tests ----
int brute(const string& s) { int b = 0; for (size_t i = 0; i < s.size(); i++) { set<char> st; for (size_t j = i; j < s.size() && !st.count(s[j]); j++) { st.insert(s[j]); b = max(b, (int)(j - i + 1)); } } return b; }
int main() {
    bool ok = true;
    ok &= Solution().lengthOfLongestSubstring("abcabcbb") == 3;
    ok &= Solution().lengthOfLongestSubstring("bbbbb") == 1;
    ok &= Solution().lengthOfLongestSubstring("pwwkew") == 3;
    ok &= Solution().lengthOfLongestSubstring("") == 0;
    mt19937 rng(3);
    for (int it = 0; it < 500 && ok; it++) {
        int n = rng() % 15; string s; for (int k = 0; k < n; k++) s += char('a' + rng() % 4);
        if (Solution().lengthOfLongestSubstring(s) != brute(s)) ok = false;
    }
    cout << (ok ? "OK 3" : "FAIL 3") << "\n";
}
