#include <bits/stdc++.h>
using namespace std;

class Solution 
{
public:
    // 水題
    int minimumAverageDifference(vector<int>& nums)
    {
        int n = nums.size();
        if (n == 1)
            return 0;

        long long total = accumulate(nums.begin(), nums.end(), 0LL);
        long long res = INT_MAX;
        int res_index = -1;
        long long curr = 0;
        for (int i = 0; i < n; ++i)
        {
            curr += nums[i];
            long long remain = total - curr;
            
            long long curr_diff;
            if (i == n - 1)
                curr_diff = abs(curr / (i + 1)); // 右半邊是空的
            else
                curr_diff = abs(curr / (i + 1) - remain / (n - 1 - i));
            if (res > curr_diff)
            {
                res = curr_diff;
                res_index = i;
            }
        }

        return res_index;
    }
};