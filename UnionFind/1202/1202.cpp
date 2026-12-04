#include <bits/stdc++.h>
using namespace std;

class Solution 
{
public:
    // 題意: 可以用pairs裡的pair無限swap s，讓s字典序最小
    // 注意到pairs本身可以變成多個圖，所以本質上pairs提供了DSU的結構
    // 所以解法是用pairs建出DSU，然後對每個DSU做sort，再一個個填回去
    // O(N log N) (因為最多N的點做sort)

    static const int N = 100005;

    int parent[N];
    vector<vector<char>> groups;
    int ptr[N]; // group用到哪個

    int findRoot(int x)
    {
        if (parent[x] < 0)
            return x;
        return parent[x] = findRoot(parent[x]);
    }

    bool Uni(int a, int b)
    {
        int r1 = findRoot(a);
        int r2 = findRoot(b);
        if (r1 == r2)
            return false;
        if (parent[r1] < parent[r2])
        {
            parent[r1] += parent[r2];
            parent[r2] = r1;
        }
        else
        {
            parent[r2] += parent[r1];
            parent[r1] = r2;
        }
        return true;
    }

    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) 
    {
        memset(parent, -1, sizeof(parent));
        groups.assign(N, {});
        memset(ptr, 0, sizeof(ptr));

        for (auto& p: pairs)
        {
            Uni(p[0], p[1]);
        }

        int n = s.size();

        // 重建出每個DSU具體有誰
        for (int i = 0; i < n; ++i)
        {
            int r = findRoot(i);
            groups[r].emplace_back(s[i]);
        }

        // 每個DSU排序
        for (auto& DSU: groups)
        {
            sort(DSU.begin(), DSU.end());
        }

        // 填回去
        string res("");
        for (int i = 0; i < n; ++i)
        {
            int r = findRoot(i);
            res += groups[r][ptr[r]];
            ++ptr[r];
        }

        return res;
    }
};