# dp杂题选做

1.[[ABC281G] Farthest City]([[ABC281G\] Farthest City - 洛谷 | 计算机科学教育新生态 (luogu.com.cn)](https://www.luogu.com.cn/problem/AT_abc281_g)) 

> 构造一个点数为 $n$ 边权都是1的无向连通图，使得 $Max\{ d_1,d_2,d_3...d_{n-1}\} < d_n$

类似题目 : [CF1657E](https://codeforces.com/contest/1657/problem/E) 

首先不难得出该图的 $d$ 为连续的，即 $\exists d_{i}=1,2,3...d_n$ ，若不连续则该图不联通。

由此想到类似 bfs分层图 的构造方式 ，将最短路相同的分为一层。[![p9MtZrj.png](https://s1.ax1x.com/2023/04/26/p9MtZrj.png)](https://imgse.com/i/p9MtZrj)

求方案数，考虑dp：设 $dp_{i,j}$ 表示已经构造 $i$ 个点，其中 最后一列放 $j$ 个的方案数,枚举上一列放k个。

边界: $dp[0][0]=1$

答案: $dp[n][1] $

考虑转移: 对于最后一列的 $j$ 个点, 他们之间可以两两连边，（下文中称为内连），也可以和前一列的 $i-j$ 个点连边（下文中称为外连） 。

对于内连，$j$ 个点两两之间可以连也可以不连，类似于 $n$ 个点的完全图的边数，转移系数 $ 2^{(j\times (j-1))\div 2}$ 。

对于外连，这 $j$ 个点每个点都可以和前一列 $k$ 个点连边，但至少连一条（减去什么都不连的方案数），否则该点则不属于该列，其中某两个点之间的选择互不影响，注意是乘法原理。转移系数：${(2^k-1)}^j$ 。

注意到方案区分节点编号，故这一列可以在 $n-1-(i-j)$ 个数中选 $j$ 个，注意 $n$ 是不能选的，所以需要减去一 。方案数为 $\dbinom{n-1-(i-j)}{j}$  。

最终的转移方程即为 
$$
dp_{i,j}=\sum_{k=1}^{i-j} \dbinom{n-1-(i-j)}{j}\times {dp_{k,i}} \times {{(2^k-1)}^j} \times 2^{(j\times (j-1))\div 2}
$$
对于 组合数 ，2的若干次幂，$2^n-1$ 的若干次幂 都是可以预处理的。要注意 2的若干次幂中指数的复杂度为 $\Theta (n^2)$ 的，而且 $2^n-1$ 的若干次幂 的底数不能是 $n$ 。 

[代码]([Submission #40955094 - AtCoder Beginner Contest 281](https://atcoder.jp/contests/abc281/submissions/40955094))