// LC 393 UTF-8 Validation
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool validUtf8(vector<int>& data) {
        int need = 0;                               // continuation bytes still expected
        for (int d : data) {
            d &= 0xFF;
            if (need == 0) {
                if ((d >> 7) == 0) need = 0;        // 0xxxxxxx: 1-byte char
                else if ((d >> 5) == 0b110) need = 1;
                else if ((d >> 4) == 0b1110) need = 2;
                else if ((d >> 3) == 0b11110) need = 3;
                else return false;                  // 10xxxxxx or 11111xxx can't start a char
            } else {
                if ((d >> 6) != 0b10) return false; // must be a continuation byte
                need--;
            }
        }
        return need == 0;                           // no unfinished character at the end
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{197,130,1}; ok &= Solution().validUtf8(a) == true; }
    { vector<int> a{235,140,4}; ok &= Solution().validUtf8(a) == false; }
    { vector<int> a{255}; ok &= Solution().validUtf8(a) == false; }
    { vector<int> a{240,162,138,147}; ok &= Solution().validUtf8(a) == true; }
    { vector<int> a{145}; ok &= Solution().validUtf8(a) == false; }
    puts(ok ? "OK 393" : "FAIL 393");
}
