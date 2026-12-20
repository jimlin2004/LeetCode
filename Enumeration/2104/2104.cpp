#include <bits/stdc++.h>
using namespace std;

class Solution 
{
public:
    // 水題
    long long subArrayRanges(vector<int>& nums) 
    {
        int n = nums.size();

        long long res = 0;

        for (int i = 0; i < n; ++i)
        {
            long long minVal = LONG_LONG_MAX;
            long long maxVal = LONG_LONG_MIN;

            for (int j = i; j < n; ++j)
            {
                minVal = min(minVal, (long long)nums[j]);
                maxVal = max(maxVal, (long long)nums[j]);

                res += (maxVal - minVal);
            }
        }

        return res;
    }
};