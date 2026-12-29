#include <bits/stdc++.h>
using namespace std;

class Solution 
{
public:
    /*
        題意:
            這是一張DAG，每個node有對應的score，求所有valid topological order中profit最大的
            profit是每個node在topological order的position * score總和
        題解:
            看到node數量只有22個，又topological order可以有交錯的順序走訪
            所以明顯是要用狀壓dp去記住走過哪些點
            然後每次要拓展新的節點v時需要知道是否v的parent都走過了
            為了加快速度需要預處理pre[v]，裡面的parent用bits去表示，之後就可以用&運算O(1)知道是否v可以走
            所以就是for loop枚舉state s，然後枚舉s時向後算s'，因為s' >= s，所以枚舉s'的前狀態s可以枚舉
            轉移式其實就是dp[s]代表走完這些點時最好的profit，所以就繼續取最好的前一個s去計算s'
            這樣就可以做到O(n * 2^n)了
    */
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) 
    {
        int numStates = (1 << n);
        vector<int> dp(numStates, -1);
        vector<int> pre(n, 0);

        // 預處理pre
        for (auto& edge: edges)
        {
            pre[edge[1]] |= (1 << edge[0]);
        }

        // 邊界條件
        dp[0] = 0;
        for (int state = 0; state < numStates; ++state)
        {
            if (dp[state] == -1) // 無法走到的state -> 跳過
                continue;
            int numCurrVisitedNodes = __builtin_popcount(state);
            // 向上枚舉
            for (int v = 0; v < n; ++v)
            {
                // 走過了
                if ((state & (1 << v)) != 0)
                    continue;
                // 看看能不能走(檢查pre)
                if ((state & pre[v]) == pre[v])
                {
                    int newState = state | (1 << v);
                    dp[newState] = max(dp[newState], dp[state] + score[v] * (numCurrVisitedNodes + 1));
                }
            }
        }

        return dp[(1 << n) - 1];
    }
};