#include <bits/stdc++.h>
using namespace std;
bool canPartition(vector<int> &nums)
{
    int sum = 0;
    for (int i = 0; i < (int)nums.size(); i++)
    {
        sum += nums[i];
    }
    if (sum % 2)
        return false;
    sum = sum / 2;
    vector<int> f(sum + 1, 0);
    for (int i = 0; i < (int)nums.size(); i++)
    {
        for (int j = sum; j >= nums[i]; j--)
        {
            f[j] = max(f[j], f[j - nums[i]] + nums[i]);
        }
    }
    // for(int i=0; i<=sum; i++){
    //     cout << f[i] << " ";
    // }
    if (f[sum] == sum)
        return true;
    return false;
}
int main()
{
    int n;
    cin >> n;
    vector<int> nums(n);
    for (int i = 0; i < n; i++)
    {
        cin >> nums[i];
    }
    cout << canPartition(nums);
}