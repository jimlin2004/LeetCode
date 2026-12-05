#include <bits/stdc++.h>
using namespace std;

class Solution 
{
public:
    /*
        題意: 要將字母序連續的字母刪除左邊那個直到最後答案
        所以難點只有要有效率的消
        
        用stack就行了
    */

    inline bool isConsecutive(char a, char b)
    {
        char next_a = (a - 'a' + 1) % 26 + 'a';
        char prev_a = (a - 'a' + 26 - 1) % 26 + 'a';
        return (prev_a == b) || (next_a == b);
    }

    string resultingString(string s) 
    {
        vector<char> sk; // vector當sk

        for (char c: s)
        {
            sk.emplace_back(c);

            while (sk.size() >= 2)
            {
                char a = sk.back();
                char b = sk[sk.size() - 2];
                if (isConsecutive(a, b))
                {
                    sk.pop_back();
                    sk.pop_back();
                }
                else
                {
                    break;
                }
            }
        }

        string res(sk.begin(), sk.end());

        return res;
    }
};