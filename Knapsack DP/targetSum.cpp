#include <bits/stdc++.h>
using namespace std;
// int findTargetSumWays(vector<int> &nums, int target)
// {
//     int sum = 0;
//     for (int i = 0; i < (int)nums.size(); i++)
//     {
//         sum += nums[i];
//     }
//     sum = sum - target;
//     if (sum % 2 || (abs(target) > sum))
//         return 0;
//     else
//         sum /= 2;
//     vector<int> dp(sum + 1, 0);
//     dp[0] = 1; //!!!
//     for (int num : nums)
//     {
//         if (num == 0)
//         {
//             for (int j = 0; j <= sum; j++)
//             {
//                 dp[j] *= 2;
//             }
//         }
//         else
//         {
//             for (int j = sum; j >= num; j--)
//             {
//                 dp[j] += dp[j - num];
//             }
//         }
//     }
//     for (int i = 0; i < (int)dp.size(); i++)
//     {
//         cout << dp[i] << " ";
//     }
//     cout << "\n";
//     return dp[sum];
// }
int findTargetSumWays(vector<int> &nums, int target)
{
    int sum = 0;
    for (int num : nums)
    {
        sum += num;
    }
    if ((sum-target) % 2 || (abs(target) > sum))
        return 0;
    else
        sum = (sum - target)/2;
    vector<int> dp(sum + 1, 0);
    dp[0] = 1;
    for (int num : nums)
    {
        if (num == 0)
        {
            for (int i = 0; i <= sum; i++)
            {
                dp[i] *= 2;
            }
        }
        else
            for (int j = sum; j >= num; j--)
            {
                dp[j] += dp[j - num];
            }
    }
    return dp[sum];
}
int main()
{
    int n, target;
    cin >> n >> target;
    target = abs(target);
    vector<int> nums(n);
    for (int i = 0; i < n; i++)
    {
        cin >> nums[i];
    }
    cout << findTargetSumWays(nums, target);
}
/*
5 3
1 1 1 2 2
*/