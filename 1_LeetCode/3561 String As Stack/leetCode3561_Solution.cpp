#include<cmath>
#include<string>
using namespace std;
class Solution {
public:
    string resultingString(string s) {
        string ans;
        //ans.reserve(s.size()); -> Runtime Optimization
        //for (char c : s) -> Simplest way to iterate a string here in cpp
        for(int i=0; i < s.length(); i++) {
            if(!ans.empty()) {
                int x = abs(ans.back() - s[i]);
                if(x == 1 || x == 25) {
                    ans.pop_back();
                    continue;
                }
            }
            ans.push_back(s[i]);
        }
        return ans;
    }
};
