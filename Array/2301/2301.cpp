#include <bits/stdc++.h>
using namespace std;

class Solution 
{
public:
    /*
        題意: sub裡的字元可以用mappings去換(每個字元只能換一次)，問s中能不能找到任何sub
        所以明顯的先建立能不能交換的bool表
        然後直接O(n x m)的去比對就行了 (輸入較小)
    */
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings)
    {
        bool canChang[256][256];
        memset(canChang, 0, sizeof(canChang));
        for (auto& p: mappings)
            canChang[p[0]][p[1]] = true;

        int n = s.size();
        int m = sub.size();
        for (int i = 0; i < n; ++i)
        {
            bool ok = true;
            for (int j = 0; j < m && ok; ++j)
            {
                if (i + j >= n)
                {
                    ok = false;
                    break;
                }
                if (!(s[i + j] == sub[j] || canChang[sub[j]][s[i + j]]))
                    ok = false;
            }
            if (ok)
                return true;
        }

        return false;
    }
};