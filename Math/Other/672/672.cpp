#include <bits/stdc++.h>
using namespace std;

class Solution 
{
public:
    /*
        題意:
            有1 ... n號燈泡，一開始都開著
            有四個按鈕
            1號按鈕: 全部flip
            2號按鈕: flip偶數燈泡
            3號按鈕: flip奇數燈泡
            4號按鈕: flip 3k + 1號的燈泡
        問操作k個按鈕，總共可以有多少不同的結果

        n跟k的範圍是1000

        解法:
        首先對於一個燈泡我們只關心它被flip奇數次還是偶數次
        按鈕的順序對這個燈泡是沒有影響的
        因此只需要枚舉
        (b1, b2, b3, b4) ∈ {0, 1}^4
        並且檢查這個狀態(mask)按得出來
        popcount(mask)是最少要按幾次 (popcount(mask) <= presses)，然後(presses - popcount(mask) % 2 == 0) -> 用一樣的按鈕按兩次抵銷 才能保持燈泡結果不變

        然後去模擬這些mask實際按出來的結果有哪些
        再觀察按鈕的規則
        b1: i % 1 == 0
        b2: i % 2 == 0
        b3: i % 2 == 1
        b4: i % 3 == 1
        所以可以發現lcm(1, 2, 3) = 6
        代表
        (i + 6) % 2 跟 i % 2 是一樣的
        (i + 6) % 3 跟 i % 3 是一樣的
        因此燈泡的週期是6
        只需要模擬前min(n, 6)的結果就能代表整個燈泡的結果
    */
    int flipLights(int n, int presses) 
    {
        // 存總共有多少種不同的結果
        unordered_map<int, bool> mp;

        // 枚舉(b1, b2, b3, b4) ∈ {0, 1}^4
        for (uint32_t mask = 0; mask < 16; ++mask)
        {
            uint32_t cnt = __builtin_popcount(mask);
            if ((cnt <= presses) && ((presses - cnt) % 2 == 0))
            {
                // 模擬
                int m = min(n, 6);

                // 用bitset處理模擬
                int state = (1 << m) - 1;
                for (int i = 1; i <= m; ++i)
                {
                    if (mask & 1)
                        state ^= (1 << (i - 1));
                    if ((mask & 2) && (i % 2 == 0))
                        state ^= (1 << (i - 1));
                    if ((mask & 4) && (i % 2 == 1))
                        state ^= (1 << (i - 1));
                    if ((mask & 8) && (i % 3 == 1))
                        state ^= (1 << (i - 1));
                }

                mp[state] = true;
            }
        }

        return mp.size();
    }
};