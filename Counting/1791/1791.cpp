#include <bits/stdc++.h>
using namespace std;

class Solution 
{
public:
    int inDeg[100005];
    // 水題
    int findCenter(vector<vector<int>>& edges) 
    {
        memset(inDeg, 0, sizeof(inDeg));
        for (auto& edge: edges)
        {
            ++inDeg[edge[0]];
            ++inDeg[edge[1]];
        }

        int m = edges.size();
        for (int u = 1; u < 100005; ++u)
        {
            if (inDeg[u] == m)
                return u;
        }

        return -1;
    }
};