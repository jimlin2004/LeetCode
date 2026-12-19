#include <bits/stdc++.h>
using namespace std;

class Solution 
{
public:
    /*
        水題
    */
    bool isPrefixString(string s, vector<string>& words) 
    {
        int n = s.size();
        bool ok = true;
        
        int j = 0;
        int k = 0;
        for (int i = 0; i < n; ++i)
        {
            if (j >= words.size())
            {
                ok = false;
                break;
            }

            if (s[i] == words[j][k])
            {
                ++k;
                if (k >= words[j].size())
                {
                    k = 0;
                    ++j;
                }
            }
            else
            {
                ok = false;
                break;
            }
        }

        return ok && (k == 0); // k == 0是因為題目的word不能被截斷
    }
};