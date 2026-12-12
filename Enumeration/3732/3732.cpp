#include <bits/stdc++.h>
using namespace std;

class Solution
{
public:
    // 枚舉
    long long maxProduct(vector<int>& nums)
    {
        sort(nums.begin(), nums.end());

        int n = nums.size();

        long long res = LONG_LONG_MIN;
        // 最後兩個
        res = max(res, (long long)nums[0] * (long long)nums[1] * -100000LL);
        res = max(res, (long long)nums[0] * (long long)nums[1] * 100000LL);
        // 最後一個配最前面一個
        res = max(res, (long long)nums[0] * (long long)nums[n - 1] * -100000LL);
        res = max(res, (long long)nums[0] * (long long)nums[n - 1] * 100000LL);
        // 最前面兩個
        res = max(res, (long long)nums[n - 1] * (long long)nums[n - 2] * -100000LL);
        res = max(res, (long long)nums[n - 1] * nums[n - 2] * 100000LL);

        return res;
    }
};