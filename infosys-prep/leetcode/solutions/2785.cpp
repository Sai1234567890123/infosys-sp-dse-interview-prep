// LC 2785 Sort Vowels in a String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string sortVowels(string s) {
        auto isV = [](char c) { return string("aeiouAEIOU").find(c) != string::npos; };
        string v;
        for (char c : s) if (isV(c)) v += c;           // collect vowels
        sort(v.begin(), v.end());                      // ASCII order: uppercase before lowercase
        int j = 0;
        for (char &c : s) if (isV(c)) c = v[j++];      // write them back into vowel slots
        return s;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    ok &= Solution().sortVowels("lEetcOde") == "lEOtcede";
    ok &= Solution().sortVowels("lYmpH") == "lYmpH";
    cout << (ok ? "OK 2785" : "FAIL 2785") << endl;
}
