#include <bits/stdc++.h>
using namespace std;

class Solution 
{
public:
    /*
        題意: 一個string可以做
        1. 分成多個substring
        2. 其中一些substring換成|substring|
        3. 將substring全部接回來
        問給定兩個s1、s2，有沒有原本的string可能encode成s1與s2?

        比如abcdefghijklmnop可以拆成[ab, cdefghijklmn, o, p]
        可以換成[ab, 12, 1, p]
        最後變成ab121p

        注意到這題有神奇的地方
        encoded後的12可以是
        原本字串是abc -> [a, bc] -> [1, 2] -> 12
        也可以是原本字串有12個字

        解法:
        要比對兩邊能不能變成一樣的
        所以還是從左到右一個個比對
        1. 字母 vs 字母 -> 直接比對
        2. 一邊是數字的時候 -> 那邊是萬用字

        所以要追蹤s1的i與s2的j
        由於有萬用字的存在，所以要額外記得一個diff標示s1的萬用字數與s2差距(s1 - s2)

        然後由於這題會有12那種多個分支異議的情況，所以要用遞迴比較好處理
        dfs(i, j, diff)
        -> 採用記憶化搜尋
        由於題目說數字最多連續3個，所以diff最多是[-999, 999]
        -> 用offset處理陣列

        剩下詳細邏輯看dfs
    */

    // diff 在 [-999, 999]之間，直接選offset = 1000
    const int OFFSET = 1000;
    bool dp[45][45][2005];
    bool vis[45][45][2005];

    bool dfs(int i, int j, int diff, const string& s1, const string& s2)
    {
        if (vis[i][j][diff + OFFSET])
            return dp[i][j][diff + OFFSET];
        
        vis[i][j][diff + OFFSET] = true;

        // 判斷結束條件
        if (i == s1.size() && j == s2.size())
        {
            return dp[i][j][diff + OFFSET] = (diff == 0);
        }

        // 兩邊都是字母且diff == 0
        if (i < s1.size() && j < s2.size() && isalpha(s1[i]) && isalpha(s2[j]) && diff == 0)
        {
            if (s1[i] == s2[j])
                return dp[i][j][diff + OFFSET] = dfs(i + 1, j + 1, diff, s1, s2);
            else
                return dp[i][j][diff + OFFSET] = false;
        }
        
        if (diff <= 0 && i < s1.size()) // 消耗s1去嘗試
        {
            if (isdigit(s1[i])) // 現在s1是數字 -> 要枚舉所有可能性
            {
                int num = 0;
                int k = i;
                while (k < s1.size() && isdigit(s1[k]))
                {
                    num = (num * 10) + (s1[k] - '0');
                    if (dfs(k + 1, j, diff + num, s1, s2))
                        return dp[i][j][diff + OFFSET] = true;
                    ++k;
                }
            }
            else // s1是字母
            {
                // s2需要有萬用字吃掉這個字母，所以diff要 < 0
                if (diff < 0 && dfs(i + 1, j, diff + 1, s1, s2))
                    return dp[i][j][diff + OFFSET] = true;
            }
        }

        if (diff >= 0 && j < s2.size()) // 消耗s2去嘗試
        {
            if (isdigit(s2[j])) // 現在s2是數字 -> 要枚舉所有可能性
            {
                int num = 0;
                int k = j;
                while (k < s2.size() && isdigit(s2[k]))
                {
                    num = (num * 10) + (s2[k] - '0');
                    if (dfs(i, k + 1, diff - num, s1, s2))
                        return dp[i][j][diff + OFFSET] = true;
                    ++k;
                }
            }
            else // s2是字母
            {
                // s1需要有萬用字吃掉這個字母，所以diff要 > 0
                if (diff > 0 && dfs(i, j + 1, diff - 1, s1, s2))
                    return dp[i][j][diff + OFFSET] = true;
            }
        }

        // 不可能
        return dp[i][j][diff + OFFSET] = false;
    }

    bool possiblyEquals(string s1, string s2) 
    {
        memset(vis, 0, sizeof(vis));

        return dfs(0, 0, 0, s1, s2);
    }
};