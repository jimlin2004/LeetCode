#include <bits/stdc++.h>
using namespace std;

class Solution
{
public:
    /*
        題意: 算string裡面所有substring的不同字母數量加總
    
        題解: (參考AI)
        切換視角
        假設現在已經知道i - 1的結尾所有子字串總分
        如果現在新的字母是s[i]，會對哪些左端點l的子字串有改變

        所以思考完就會發現要記錄lastPos[s[i]]
        每次有字母s[i]進來時會有i - lastPos[s[i]]個字串都多貢獻1分
        而l <= lastPos[s[i]]的那先子字串分數不變

        所以就是
        curr紀錄目前以i為結尾的字串總分
        每次都要更新curr
        然後res += curr

        這樣就能O(n)了
        突然發現好像學過
    */
    long long appealSum(string s)
    {
        int lastPos[200];
        memset(lastPos, -1, sizeof(lastPos));

        int n = s.size();

        long long curr = 0;
        long long res = 0;

        for (int i = 0; i < n; ++i)
        {
            curr += i - lastPos[s[i]];
            res += curr;
            lastPos[s[i]] = i;
        }

        return res;
    }
};