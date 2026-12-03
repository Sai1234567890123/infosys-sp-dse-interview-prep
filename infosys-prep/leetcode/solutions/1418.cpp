// LC 1418 Display Table of Food Orders in a Restaurant
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<string>> displayTable(vector<vector<string>>& orders) {
        set<string> foods;                              // sorted food names
        map<int, map<string, int>> cnt;                 // table (numeric order) -> food -> count
        for (auto &o : orders) {
            foods.insert(o[2]);
            cnt[stoi(o[1])][o[2]]++;
        }
        vector<vector<string>> res;
        vector<string> header{"Table"};
        header.insert(header.end(), foods.begin(), foods.end());
        res.push_back(header);
        for (auto &[table, m] : cnt) {
            vector<string> row{to_string(table)};
            for (auto &f : foods) row.push_back(to_string(m.count(f) ? m[f] : 0));
            res.push_back(row);
        }
        return res;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<vector<string>> o{{"David","3","Ceviche"},{"Corina","10","Beef Burrito"},{"David","3","Fried Chicken"},{"Carla","5","Water"},{"Carla","5","Ceviche"},{"Rous","3","Ceviche"}};
      ok &= Solution().displayTable(o) == vector<vector<string>>{{"Table","Beef Burrito","Ceviche","Fried Chicken","Water"},{"3","0","2","1","0"},{"5","0","1","0","1"},{"10","1","0","0","0"}}; }
    { vector<vector<string>> o{{"James","12","Fried Chicken"},{"Ratesh","12","Fried Chicken"},{"Amadeus","12","Fried Chicken"},{"Adam","1","Canadian Waffles"},{"Brianna","1","Canadian Waffles"}};
      ok &= Solution().displayTable(o) == vector<vector<string>>{{"Table","Canadian Waffles","Fried Chicken"},{"1","2","0"},{"12","0","3"}}; }
    { vector<vector<string>> o{{"Laura","2","Bean Burrito"},{"Jhon","2","Beef Burrito"},{"Melissa","2","Soda"}};
      ok &= Solution().displayTable(o) == vector<vector<string>>{{"Table","Bean Burrito","Beef Burrito","Soda"},{"2","1","1","1"}}; }
    cout << (ok ? "OK 1418" : "FAIL 1418") << endl;
}
