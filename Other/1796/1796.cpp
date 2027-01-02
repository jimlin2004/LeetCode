#include <bits/stdc++.h>
using namespace std;

class Solution
{
public:
    // 水題
    int secondHighest(string s)
    {
        char max1 = CHAR_MIN;
        char max2 = CHAR_MIN;

        for (char c: s)
        {
            if (isdigit(c))
            {
                if (c > max1)
                {
                    max2 = max1;
                    max1 = c;
                }
                else if (max1 > c && c > max2)
                {
                    max2 = c;
                }
            }
        }

        return (max2 == CHAR_MIN) ? -1 : (max2 - '0');
    }
};