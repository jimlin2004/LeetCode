class Solution 
{
public:
    /*
        題意: 第i run會打開/關閉 第i個倍數的燈泡
        一開始全關
        問第n run後剩幾個打開

        其實就是看一下哪些燈泡會被操作奇數次
        每個燈泡i在第x run (i 被 x 整除 -> x是i的因數)時才會被操作
        所以明顯就是那些因數個數是奇數的

        哪些是呢 -> 只有完全平方數符合
        所以就是找n以內的完全平方數
    */
    int bulbSwitch(int n) 
    {
        int res = 0;
        for (long long i = 1; i * i <= n; ++i)
            ++res;
        return res;
    }
};