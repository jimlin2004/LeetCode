#include <bits/stdc++.h>
using namespace std;

class Solution 
{
public:
    // 依舊前綴後綴枚舉中間
    int longestArithmetic(vector<int>& nums) 
    {
        int n = nums.size();
        // 左邊的數列長度(包含)
        vector<int> L(n);
        // 右邊的數列長度(包含)
        vector<int> R(n);

        L[0] = 1;
        L[1] = 2;
        for (int i = 2; i < n; ++i)
        {
            if (nums[i - 1] - nums[i - 2] == nums[i] - nums[i - 1])
                L[i] = L[i - 1] + 1;
            else
                L[i] = 2; // 至少與前一個可以湊
        }

        R[n - 1] = 1;
        R[n - 2] = 2;
        for (int i = n - 3; i >= 0; --i)
        {
            if (nums[i + 2] - nums[i + 1] == nums[i + 1] - nums[i])
                R[i] = R[i + 1] + 1;
            else
                R[i] = 2; // 至少與前一個可以湊
        }

        int res = 0;
        // 枚舉中間點
        for (int i = 0; i < n; ++i)
        {
            // 左邊沒數字
            if (i == 0)
            {
                res = max(res, R[i + 1] + 1);
            }
            else if (i == n - 1) // 右邊沒數字
            {
                res = max(res, L[i - 1] + 1);
            }
            else // 1 <= i <= n - 2
            {
                // 只接單邊
                res = max(res, max(L[i - 1] + 1, R[i + 1] + 1));
                // 嘗試接兩邊
                if ((nums[i + 1] - nums[i - 1]) % 2 == 0) // 必須是偶數
                {
                    int d = (nums[i + 1] - nums[i - 1]) / 2;
                    // 左邊能多長
                    int l = 1;
                    if (i >= 2 && nums[i - 1] - nums[i - 2] == d)
                        l = L[i - 1];
                    // 右邊能多長
                    int r = 1;
                    if (i <= n - 3 && nums[i + 2] - nums[i + 1] == d) 
                        r = R[i + 1];
                    
                    res = max(res, l + r + 1);
                }
            }
        }

        return res;
    }
};