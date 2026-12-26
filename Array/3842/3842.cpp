#include <bits/stdc++.h>
using namespace std;

class Solution 
{
public:
    int states[105];

    // 水題
    vector<int> toggleLightBulbs(vector<int>& bulbs) 
    {
        memset(states, 0, sizeof(states));
        for (int bulb: bulbs)
            states[bulb] ^= 1;
        
        vector<int> res;
        for (int i = 1; i <= 100; ++i)
        {
            if (states[i])
                res.emplace_back(i);
        }

        return res;
    }
};