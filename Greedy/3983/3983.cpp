#include <bits/stdc++.h>
using namespace std;

class Solution 
{
public:
    /*
        可以換掉s的其中一個字，問s能不能是t的subsequence
        
        每次O(|t|)可以檢查s是不是t的subsequence
        但如果枚舉s的每個字需要O(|s| * |t|)
        會超時

        解法是用貪婪去想
        當枚舉s[i]是要更換的字元時
        需要知道s[0 ... i - 1]的字串可以在t中找到subsequence (盡量靠左)
        需要知道s[i + 1 ... |s| - 1]的字串可以在t中找到subsequence (盡量靠右)
        就能夠做到O(|s| + |t|)了
    */

    bool canMakeSubsequence(string s, string t) 
    {
        int n = s.size();
        int m = t.size();

        // 前綴subsequence匹配位置(盡量靠左)
        // 配不到時設為m
        vector<int> prefixPos(n, m);
        // 後綴subsequence匹配位置(盡量靠右)
        // 配不到時設為-1
        vector<int> suffixPos(n, -1);

        // 前綴
        int j = 0;
        for (int i = 0; i < m; ++i)
        {
            if (s[j] == t[i])
            {
                prefixPos[j] = i;
                ++j;
                if (j >= n)
                    break;
            }
        }

        // 後綴
        j = n - 1;
        for (int i = m - 1; i >= 0; --i)
        {
            if (s[j] == t[i])
            {
                suffixPos[j] = i;
                --j;
                if (j < 0)
                    break;
            }
        }

        // 如果原本s就是t的subsequence
        if (prefixPos[n - 1] != m)
            return true;
        // 枚舉中間點
        for (int i = 0; i < n; ++i)
        {
            int L = (i == 0) ? -1 : prefixPos[i - 1]; // 左半段最後匹配到t的位置(靠左)
            int R = (i == n - 1) ? m : suffixPos[i + 1]; // 右半段最早匹配到t的位置(靠右)
            if (R - L >= 2)
                return true;
        }

        return false;
    }
};