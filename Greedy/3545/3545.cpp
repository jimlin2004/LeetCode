#include <bits/stdc++.h>
using namespace std;

class Solution 
{
public:
    // 有一點麻煩的水題
    int minDeletion(string s, int k) 
    {
        int cnt[300];
        memset(cnt, 0, sizeof(cnt));

        for (char c: s)
            ++cnt[c];
        
        vector<pair<int, char>> alphaCntVec;
        for (char c = 'a'; c <= 'z'; ++c)
        {
            if (cnt[c] > 0)
                alphaCntVec.emplace_back(make_pair(cnt[c], c));
        }

        sort(alphaCntVec.begin(), alphaCntVec.end());

        int m = alphaCntVec.size() - k;
        int res = 0;
        for (int i = 0; i < m; ++i)
            res += alphaCntVec[i].first;

        return res;
    }
};