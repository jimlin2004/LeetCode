#include <bits/stdc++.h>
using namespace std;

class Solution 
{
public:
    /*
        完全就是歐拉路徑的靶題，一定有解
        只有點的編號是10^9，但實際點的數量沒那麼多，所以離散化就好了
    */

    vector<int> nodeVals; // 離散化用
    int N; // 點數量
    vector<vector<int>> G;
    // 歐拉路徑用
    vector<int> inDeg;
    vector<int> outDeg;

    inline int getID(int val)
    {
        return lower_bound(nodeVals.begin(), nodeVals.end(), val) - nodeVals.begin();
    }

    // 歐拉路徑用的post-order DFS
    // 走完之後就將edge拿掉
    // 遞迴之後才放到路徑中
    // 最後要在reverse路徑
    void dfs(int u, vector<int>& path)
    {
        // 這裡要用while去判斷，因為很可能遞迴的過程中G[u]的邊會先被拔掉
        // 所以不能用for loop
        while (!G[u].empty())
        {
            // 因為要pop edge，所以取最後面最方便
            int v = G[u].back();
            // pop edge
            G[u].pop_back();
            
            dfs(v, path);
            // post-order
        }
        path.emplace_back(nodeVals[u]); // 要變回原本的數值
    }

    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) 
    {
        // 先處理離散化
        for (auto& p: pairs)
        {
            nodeVals.emplace_back(p[0]);
            nodeVals.emplace_back(p[1]);
        }
        sort(nodeVals.begin(), nodeVals.end());
        nodeVals.erase(unique(nodeVals.begin(), nodeVals.end()), nodeVals.end());
    
        // 建圖
        N = nodeVals.size();
        G.assign(N + 5, {});
        inDeg.assign(N + 5, 0);
        outDeg.assign(N + 5, 0);
        for (auto& p: pairs)
        {
            int u = getID(p[0]);
            int v = getID(p[1]);
            G[u].emplace_back(v);
            ++inDeg[v];
            ++outDeg[u];
        }

        int s = -1; // 起點
        // 先找有沒有點outDeg - inDeg = 1
        for (int i = 0; i < N; ++i)
        {
            if (outDeg[i] - inDeg[i] == 1)
            {
                s = i;
                break;
            }
        }

        if (s == -1) // 沒有奇點，這時候是歐拉迴圈，隨便出發都可以
            s = 0;
        
        vector<int> path;
        dfs(s, path);
        // 記得reverse
        reverse(path.begin(), path.end());

        vector<vector<int>> res;
        for (int i = 1; i < path.size(); ++i)
        {
            res.emplace_back(vector<int>{path[i - 1], path[i]});
        }

        return res;
    }
};