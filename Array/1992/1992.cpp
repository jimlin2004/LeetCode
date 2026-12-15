#include <bits/stdc++.h>
using namespace std;

class Solution 
{
public:
    // 直接模擬
    vector<vector<int>> findFarmland(vector<vector<int>>& land) 
    {
        int m = land.size();
        int n = land[0].size();

        vector<vector<int>> res;
        // 找左上角
        for (int i = 0; i < m; ++i)
        {
            for (int j = 0; j < n; ++j)
            {
                if (land[i][j] == 1)
                {
                    // 找w
                    int w = 1;
                    for (w; w + j < n && land[i][j + w] == 1; ++w);
                    // 找h
                    int h = 1;
                    for (h; h + i < m && land[i + h][j] == 1; ++h);

                    // 清空
                    for (int di = 0; di < h; ++di)
                    {
                        for (int dj = 0; dj < w; ++dj)
                        {
                            land[i + di][j + dj] = 0;
                        }
                    }

                    res.emplace_back(vector<int>({i, j, i + h - 1, j + w - 1}));
                }
            }
        }

        return res;
    }
};