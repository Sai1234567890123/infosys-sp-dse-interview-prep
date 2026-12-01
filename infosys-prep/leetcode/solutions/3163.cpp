// LC 3163 String Compression III
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string compressedString(string word) {
        string comp;
        int n = word.size(), i = 0;
        while (i < n) {
            int j = i;
            while (j < n && word[j] == word[i] && j - i < 9) j++; // run of same char, at most 9 long
            comp += char('0' + (j - i));
            comp += word[i];
            i = j;
        }
        return comp;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    if (Solution().compressedString("abcde") != "1a1b1c1d1e") ok = false, cout << "FAIL 3163 ex1\n";
    if (Solution().compressedString("aaaaaaaaaaaaaabb") != "9a5a2b") ok = false, cout << "FAIL 3163 ex2\n";
    if (ok) cout << "OK 3163\n";
}
