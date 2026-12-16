#include <bits/stdc++.h>
using namespace std;

class Solution 
{
public:
    /*
        可以換一個數字，要找到最長不下降subarray
        所以就是處理前後綴然後枚舉中間點結束
    */
    int longestSubarray(vector<int>& nums) 
    {
        int n = nums.size();
        
        vector<int> L(n); // L[i] = n -> 第i個以前(包含)，有n個連續不嚴格遞減的數字
        vector<int> R(n); // R[i] = n -> 第i個以後(包含)，有n個連續不嚴格遞增的數字

        L[0] = 1;
        for (int i = 1; i < n; ++i)
        {
            if (nums[i - 1] <= nums[i])
                L[i] = L[i - 1] + 1;
            else
                L[i] = 1;
        }

        R[n - 1] = 1;
        for (int i = n - 2; i >= 0; --i)
        {
            if (nums[i + 1] >= nums[i])
                R[i] = R[i + 1] + 1;
            else
                R[i] = 1;
        }

        // 枚舉中間點
        int res = 0;
        for (int i = 0; i < n; ++i)
        {
            int l = (i == 0) ? 0 : L[i - 1];
            int r = (i == n - 1) ? 0 : R[i + 1];

            // 看看能不能接起來
            if (i == 0 || i == n - 1 || nums[i - 1] <= nums[i + 1])
                res = max(res, l + r + 1);
            else // 接不起來，那就是兩邊選長的
                res = max(res, max(l + 1, r + 1));
        }

        return res;
    }
};