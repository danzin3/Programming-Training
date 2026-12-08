#include<vector>
#include<numeric>
#include<cstdlib>
#include<cstdint>
using namespace std;
class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size(), ans = 0;
        int64_t minDiff = INT64_MAX, absDiff = 0;
        int64_t leftSum = 0, rightSum = 0, leftAvg = 0, rightAvg = 0;
        int64_t totalSum = accumulate(nums.begin(), nums.end(), int64_t(0));
        for(int i = 0; i < n; i++) {
            leftSum += nums[i];
            rightSum = totalSum - leftSum;
            leftAvg = leftSum / (i + 1);
            rightAvg = (i == n - 1) ? 0 : rightSum / (n - i - 1);
            absDiff = abs(leftAvg - rightAvg);
            if(absDiff < minDiff) {
                minDiff = absDiff;
                ans = i;
            }
        }
        return ans;
    }
};
