#include <bits/stdc++.h>
using namespace std;

class Solution 
{
public:
    /*
        題意:
            可以將units[i]裡搬走一個item到別人那
            然後units[i]就不能動了

            求 sum_i of (min_j unit[i][j])

            解法:
            首先如果要從units[i]拿走item
            那一定是拿走units[i]中最小的

            問題是要搬去哪?
            原本想法是搬去原本有更小的
            但舉個例
            A: [1, 100]
            B: [5, 6]
            這樣只會將B的5搬到A，答案是6
            但最佳解是A的1搬去B，答案是101

            上升到m個units，希望讓更多的units丟掉min
            但要丟去哪，注意到如果丟到許多不同units中會拖累其他unit
            然後這個垃圾桶並不一定是有全域最小的那個，因為可能他的第二小很大
            所以做法是要枚舉垃圾桶
    */
    long long maxRatings(vector<vector<int>>& units) 
    {
        int n = units.size();
        vector<int> ranking(n, 0); // 每個units的第二小
        int globalMin = INT_MAX; // 全域最小
        for (int i = 0; i < n; ++i)
        {
            if (units[i].size() < 2) // 沒有m2
                ranking[i] = units[i][0]; // 不用搬走
            else
            {
                // 找第二小
                nth_element(units[i].begin(), units[i].begin() + 1, units[i].end());
                ranking[i] = units[i][1];
            }

            globalMin = min(globalMin, units[i][0]); // 此時units[i][0]一定是units[i]最小
        }

        // 先加起來
        long long sumOfRanking = accumulate(ranking.begin(), ranking.end(), 0LL);
        long long res = 0;
        // 枚舉垃圾桶
        for (int i = 0; i < n; ++i)
        {
            res = max(res, sumOfRanking - ranking[i] + globalMin);
        }

        return res;
    }
};