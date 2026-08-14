# DP 合集

打算在五天内写完，会大体分为 基础 DP 类型，DP 优化方式，DP 状态设计。注重于模型化。

参考资料：

- [dp 题方法总汇 - 洛谷专栏 (luogu.com)](https://www.luogu.com/article/ki71nw88)
- [DP 优化方法大杂烩 I. - qAlex_Weiq - 博客园 (cnblogs.com)](https://www.cnblogs.com/alex-wei/p/DP_Involution.html) [DP 做题记录 - qAlex_Weiq - 博客园 (cnblogs.com)](https://www.cnblogs.com/alex-wei/p/simple_DP.html) [DP 优化小技巧 - qAlex_Weiq - 博客园 (cnblogs.com)](https://www.cnblogs.com/alex-wei/p/dp_tricks.html)
- [OI TRICKS - _Famiglistimo - 博客园 (cnblogs.com)](https://www.cnblogs.com/wyb-sen/p/17234499.html#:~:text=我们尝试证明：对于总) [zxy的思维技巧 - C202044zxy - 博客园 (cnblogs.com)](https://www.cnblogs.com/C202044zxy/p/15126199.html)

初步理解：如果可以找到一种生成方式，能恰好（**逐步**）**刻画出所有满足条件的解**，并且中途为了判定符合条件以及为了辅助求出权值所记录的信息**是局部的或可能性较少**的，那就有机会使用 dp。当然进一步地，如果有更好的结论能刻画模型，使得无需逐步生成解（解的可能性只有 $O(1)$ 种或可以通过某类极简单的方式生成），那就是贪心、构造、直接计数或其他无算法题了。

DP 大体便可分为三类：最优化，计数，可行性。最优化需要满足**最优子结构**，计数要注意**去重**，可行性一般可以用**bitset**优化，也可能**转成最优化并减少维度。**

# 基于特殊结构的 DP

## 1. 括号序列

狭义的括号序列就是类似于 [**P7914** [CSP-S 2021] 括号序列](https://www.luogu.com.cn/problem/P7914) 的直接计数，广义的，对于序列 $a_n$，有 $\min \ge 0$ 甚至更宽松的条件都可看做若干括号的形式。

括号序列的**生成套路**：

- 拆成 $+1,-1$，记录前缀和，最小值。
- 括号树上拆。这样会算重，但是可以用于**最优化问题**。
- 拆第一对括号（代表元）。相当于括号树三度化，这样可以有效避免**算重**。
- 视作折线，利用容斥技巧。

例题：

1. [Bracket Insertion - 洛谷 | 计算机科学教育新生态 (luogu.com.cn) ](https://www.luogu.com.cn/problem/CF1781F)：

   > 给定 $n$，重复操作 $n$ 次，求最终括号序列合法的概率：
   >
   > - 每一次随机选择一个位置，$p$ 的概率添加 `()`，$1-p$ 的概率添加 `)(`。
   >
   > $n\le 500$。

   题解：[CF1781F Bracket Insertion - 洛谷专栏 (luogu.com.cn)](https://www.luogu.com.cn/article/ygusibvd)

   常规的括号匹配是从结果出发**区间 DP**，但是本题这样并不好维护过程，不难发现总方案数为 $1\times 3\times...\times (2n-1)$，因此**求概率转变为计数方案**。

   我们采用方法 $1$，来计数，即常规的 $+1,-1$，总和为 $0$ 是一定满足的，只需满足中间的过程中最小值始终大于 $0$ 即可。

   **进一步观察发现和位置无关，**于是将问题转化为：有一个集合 $S=\{0\}$，每次等概率从中拿出一个元素 $x$，$p$ 的概率变成 $x,x+1,x$，$1-p$ 的概率变成 $x,x-1,x$。求 $n$ 次操作过程中最小值始终大于等于 $0$ 的方案数。

   初始想法是设 $f_{n,mn,mx}$ 表示目前集合中有 $n$ 个数，$0$ 的个数和 $1$ 的个数分别是多少，那么有转移：
   $$
   f_{n,c0,c1}=p\times f_{n-1,c0+1,c1-1}+(1-p) f_{n-1,c}
   $$
   官方题解的做法是设 $f_{n,x}$ 表示初始是 $x$，经过 $n$ 次操作合法的方案数。
   $$
   f_{n,x}=\sum_{i=0}^{n-1} \sum_{j=0}^{n-1-i} p\times \binom{n-1}{i}\binom{n-1-i}{j}f_{i,x}f_{j,x+1}f_{n-i-j,x}
   $$
   实际上就是**第一步手动算，再枚举分配给的三个位置**。


## 2. 树上背包









