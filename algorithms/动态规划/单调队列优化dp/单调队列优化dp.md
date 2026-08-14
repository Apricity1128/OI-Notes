# 单调队列优化dp

2023-3-16,2023-6-24

> 暑假先把春季一些该补的补回来

P1886[滑动窗口 /【模板】单调队列](https://www.luogu.com.cn/problem/P1886)

一遍过了

[求m区间内的最小值](https://www.luogu.com.cn/problem/P1440)

因为输出没有 `printf` 被黄题卡常了，1e6以上一定注意读入卡常

[U162964 烽火传递](https://www.luogu.com.cn/problem/U162964)

先往队列里放一个0保证前几个可以从自己开始。

[U162981 最大连续和](https://www.luogu.com.cn/problem/U162981)

问题等价于找区间内最小的前缀和，注意先放个0

[P1714 切蛋糕](https://www.luogu.com.cn/problem/P1714)

我服了跟上一题一样

[P2627 [USACO11OPEN]Mowing the Lawn G](https://www.luogu.com.cn/problem/P2627)

正难则反，问不能超过连续k个，转变为求不能相隔超过k个的最小值，最后减去最小值就是答案的最大值。

[P3572 [POI2014]PTA-Little Bird](https://www.luogu.com.cn/problem/P3572)

单调队列应该是 $f$ 单调递增， $f$ 相同时选择 $a$ 最大的那个 。

``		while(!q.empty()&&(f[q.back()]>f[i]||(a[q.back()]<a[i]&&f[q.back()]==f[i]))) q.pop_back();``

如果起点从1开始那就一开始把1入队列

如果起点从0开始，也就是小于k的数可以从自己开始，就把0入队列。

[P3957 [NOIP2017 普及组] 跳房子](https://www.luogu.com.cn/problem/P3957)



- 
- 
- 
- 
- 
- 
- [P2216 [HAOI2007]理想的正方形](https://www.luogu.com.cn/problem/P2216)
- [P3088 [USACO13NOV]Crowded Cows S](https://www.luogu.com.cn/problem/P3088)
- [P2569 [SCOI2010]股票交易](https://www.luogu.com.cn/problem/P2569)
- [P1725 琪露诺](https://www.luogu.com.cn/problem/P1725)
- [P1776 宝物筛选](https://www.luogu.com.cn/problem/P1776)
- [P3089 [USACO13NOV]Pogo-Cow S](https://www.luogu.com.cn/problem/P3089)
- [P3522 [POI2011]TEM-Temperature](https://www.luogu.com.cn/problem/P3522)
- [P3800 Power收集](https://www.luogu.com.cn/problem/P3800)