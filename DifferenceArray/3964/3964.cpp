#include <bits/stdc++.h>
using namespace std;

class Solution 
{
public:
    /*
        題意:
            lights[i] = v是原本就有燈可以照亮[i - v, i + v]的範圍
            現在可以自由地在j插燈，可以照亮[j - 1, j + 1]的範圍
            問最少要插幾個新的燈
        解法:
            可以當最少線段去解sort + greedy O(n log n)
            也可以用差分去標記有沒有被照亮過然後greedy的選 O(n)
    */

    static const int maxn = 100005;
    int diff[maxn];
    int isCovered[maxn];

    int minLights(vector<int>& lights) 
    {
        memset(diff, 0, sizeof(diff));

        int n = lights.size();
        for (int i = 0; i < n; ++i)
        {
            if (lights[i] > 0)
            {
                int l = max(0, i - lights[i]);
                int r = min(n - 1, i + lights[i]);
                // 差分陣列標記
                diff[l] += 1;
                diff[r + 1] -= 1;
            }
        }

        // 重建isCovered
        isCovered[0] = diff[0];
        for (int i = 1; i < n; ++i)
            isCovered[i] = isCovered[i - 1] + diff[i];
        
        // greedy補燈，如果isCovered[i] == 0 -> 插在i + 1創造最大價值
        int cnt = 0;
        for (int i = 0; i < n; ++i)
        {
            if (isCovered[i] == 0)
            {
                ++cnt;
                int l = max(0, i);
                int r = min(i + 2, n - 1);
                for (int j = l; j <= r; ++j)
                    isCovered[j] += 1;
            }
        }

        return cnt;
    }
};