#include <bits/stdc++.h>
using namespace std;

class Solution 
{
public:
    // 水題
    string kthDistinct(vector<string>& arr, int k) 
    {
        unordered_map<string, int> mp;
        for (const string& str: arr)
            ++mp[str];
        
        int cnt = 0;
        for (const string& str: arr)
        {
            if (mp[str] > 1)
                continue;
            ++cnt;
            if (cnt == k)
                return str;
        }

        return "";
    }
};