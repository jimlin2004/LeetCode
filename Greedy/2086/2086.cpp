#include <bits/stdc++.h>
using namespace std;

class Solution 
{
public:
    /*
        題意: string上 . 是空的，H是有倉鼠
        每隻倉鼠旁邊(i - 1或i + 1)要放食物，問最少放幾個

        解法:
        把倉鼠當成i - 1 到 i + 1的線段
        那明顯的就是當這隻倉鼠還沒被涵蓋到的時候就優先選 i + 1 
        跟greedy那個線段往後插旗子可以創造最大價值的想法一樣

        所以當面一隻沒處理的H
        1. 優先往i + 1放食物
        2. 如果i + 1不能放，只能放i - 1
        3. 如果都不能，此題無解

        這樣O(N)秒了
    */
    int minimumBuckets(string hamsters) 
    {
        int n = hamsters.size();
        
        int res = 0;
        
        for (int i = 0; i < n; ++i)
        {
            if (hamsters[i] == 'H')
            {
                // 先看看這隻i - 1有沒有已經放過食物了
                if (i - 1 >= 0 && hamsters[i - 1] == 'F')
                    continue;
                // 先嘗試i + 1
                if (i + 1 < n && hamsters[i + 1] == '.')
                {
                    hamsters[i + 1] = 'F';
                    ++res;
                }
                // 再試試放i - 1
                else if (i - 1 >= 0 && hamsters[i - 1] == '.')
                {
                    hamsters[i - 1] = 'F';
                    ++res;
                }
                else
                {
                    // 無解
                    return -1;
                }
            }
        }

        return res;
    }
};