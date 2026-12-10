#include <bits/stdc++.h>
using namespace std;

class Solution 
{
public:
    /*
        題目寫得很爛
        就是根據operations的操作
        把nums的字換掉 (數字都是唯一的)
        水題
    */

    int pos[1000005];

    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) 
    {
        memset(pos, -1, sizeof(pos));
        int n = nums.size();
        for (int i = 0; i < n; ++i)
        {
            pos[nums[i]] = i;
        }

        for (auto& operation: operations)
        {
            nums[pos[operation[0]]] = operation[1];
            pos[operation[1]] = pos[operation[0]];
            pos[operation[0]] = -1;
        }

        return nums;
    }
};