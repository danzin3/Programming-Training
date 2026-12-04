#include <vector>
#include <climits>
using namespace std;
class Solution
{
public:
    int maximumSaleItems(vector<vector<int>> &items, int budget)
    {
        int n = items.size();
        vector<int> firstPurchaseGain(n, 1);
        int minPrice = INT_MAX;
        for (int i = 0; i < n; i++)
        {
            if (items[i][1] < minPrice)
            {
                minPrice = items[i][1];
            }
            for (int k = 0; k < n; k++)
            {
                if (i != k && items[k][0] % items[i][0] == 0)
                {
                    firstPurchaseGain[i]++;
                }
            }
        }
        vector<int> dp(budget + 1, -1);
        dp[0] = 0;
        for (int i = 0; i < n; i++)
        {
            int price = items[i][1];
            int gain = firstPurchaseGain[i];
            for (int g = budget; g >= price; g--)
            {
                if (dp[g - price] != -1)
                {
                    int candidate = dp[g - price] + gain;
                    if (candidate > dp[g])
                    {
                        dp[g] = candidate;
                    }
                }
            }
        }
        int ans = 0;
        for (int g = 0; g <= budget; g++)
        {
            if (dp[g] != -1)
            {
                int extraCopies = (budget - g) / minPrice;
                int total = dp[g] + extraCopies;
                if (total > ans)
                {
                    ans = total;
                }
            }
        }
        return ans;
    }
};
