#include <bits/stdc++.h>
using namespace std;

class Solution
{
public:
    /*
        數金字塔

        觀察
         *
        *** 是1個

          *
         ***
        ***** 是5個

        以下與AI討論
        明顯有子結構與結合大結構，因此需要dp
        觀察到每個金字塔都有個頂點
        因此我們想要知道以(r, c)作為頂點的金字塔有幾個
        也就是說從(r, c)出發最多有幾層

        因此設定dp[r][c] = h -> 以(r, c)去算最多有幾層
        後續只要sum of dp[r][c]就是總共的金字塔數量了

        觀察到
          *
         ***
        *****
        實際可以看成第一層有一個
         *
        ***
        底下還有3個
        由於現在dp[r][c] = h
        所以明顯的(r, c)為頂點的金字塔會受限於下方三個
        (r + 1, c - 1), (r + 1, c), (r + 1, c + 1)
        的金字塔高度
        因此
        dp[r][c] = min(dp[r + 1][c - 1], dp[r + 1][c], dp[r + 1][c + 1]) + 1

        另外題目還要算倒金字塔，所以乾脆將grid整個倒過來就好了
    */
    
    int dp[1005][1005];

    int solve(const vector<vector<int>>& grid)
    {
        int m = grid.size();
        int n = grid[0].size();

        for (int i = m - 1; i >= 0; --i)
        {
            for (int j = 0; j < n; ++j)
            {
                // 最後一層不能蓋成金字塔
                if (i == m - 1)
                    dp[i][j] = 0;
                // 最左邊或最右邊不能蓋成金字塔
                else if (j == 0 || j == n - 1)
                    dp[i][j] = 0;
                else
                {
                    if (grid[i][j] == 1 && grid[i + 1][j - 1] == 1 && grid[i + 1][j] == 1 && grid[i + 1][j + 1] == 1)
                    {
                        dp[i][j] = min({dp[i + 1][j - 1], dp[i + 1][j], dp[i + 1][j + 1]}) + 1;
                    }
                    else
                        dp[i][j] = 0; // 不能當頂點
                }
            }
        }

        // 每隔sum起來就是答案
        int res = 0;
        for (int i = 0; i < m; ++i)
        {
            for (int j = 0; j < n; ++j)
            {
                res += dp[i][j];
            }
        }

        return res;
    }

    int countPyramids(vector<vector<int>>& grid)
    {
        // 正金字塔
        int res1 = solve(grid);
        // 倒金字塔
        reverse(grid.begin(), grid.end());
        int res2 = solve(grid);

        return res1 + res2;
    }
};