#include <unordered_map>
#include <vector>
using namespace std;
class Solution {
public:
    vector<int> arrayChange(vector<int>& nums,
                            vector<vector<int>>& operations) {
        int n = nums.size();
        unordered_map<int, int> mapElements;
        mapElements.reserve(n);
        for(int i = 0; i < n; i++) {
            mapElements[nums[i]] = i; //mapElements.insert({nums[i], i});
        }
        for(const auto& op : operations) {
            int index = mapElements[op[0]];
            nums[index] = op[1];
            mapElements.erase(op[0]);
            mapElements[op[1]] = index;
        }
        return nums;
    }
};
