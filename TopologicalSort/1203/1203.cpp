#include <bits/stdc++.h>
using namespace std;

class Solution 
{
public:
    /*
        題目是指同一個group要黏在一起
        然後beforeItems[i]是指beforeItems[i]的東西都要在i之前

        所以拆解題目就是group之間做拓樸
        group內部再做拓樸
    */
    vector<vector<int>> G; // group之間
    vector<int> indegreeG;
    vector<vector<int>> groupG; // group內 (只連同組之間的邊)
    vector<int> indegreeGroupG;

    vector<int> toposort(vector<vector<int>>& adj, vector<int>& indegree, int nodeCnt)
    {
        vector<int> res;

        queue<int> q;
        for (int u = 0; u < nodeCnt; ++u)
        {
            if (indegree[u] == 0)
                q.push(u);
        }

        while (!q.empty())
        {
            int u = q.front();
            q.pop();

            res.emplace_back(u);

            for (int v: adj[u])
            {
                --indegree[v];
                if (indegree[v] == 0)
                    q.push(v);
            }
        }

        return res;
    }

    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) 
    {
        // 直接將沒有group的人分配自己一個group
        int maxGroupID = m - 1;
        for (int i = 0; i < n; ++i)
        {
            if (group[i] == -1)
                group[i] = ++maxGroupID;
        }

        G.assign(maxGroupID + 5, {});
        indegreeG.assign(maxGroupID + 5, 0);
        groupG.assign(n + 5, {});
        indegreeGroupG.assign(n + 5, 0);

        // 處理邊
        for (int u = 0; u < n; ++u)
        {
            for (int v: beforeItems[u])
            {
                // group內部邊
                if (group[u] == group[v])
                {
                    groupG[v].emplace_back(u);
                    ++indegreeGroupG[u];
                }
                // group之間的邊
                else
                {
                    G[group[v]].emplace_back(group[u]);
                    ++indegreeG[group[u]];
                }
            }
        }

        // 各個group內部做拓樸先排好
        vector<int> nodeOrder = toposort(groupG, indegreeGroupG, n);
        if (nodeOrder.size() < n) // 有某些group內部有環
            return {};
        vector<vector<int>> groupNodes(maxGroupID + 5, vector<int>());
        // 各自group的順序填好
        for (int node: nodeOrder)
        {
            groupNodes[group[node]].emplace_back(node);
        }

        // group之間做拓樸
        vector<int> groupOrder = toposort(G, indegreeG, maxGroupID + 1);
        if (groupOrder.size() < maxGroupID + 1) // group之間有環
            return {};

        // 填答案
        vector<int> res;
        for (int groupID: groupOrder)
        {
            for (int node: groupNodes[groupID])
                res.emplace_back(node);
        }

        return res;
    }
};