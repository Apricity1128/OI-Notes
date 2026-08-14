

# 模拟赛

## T1

> 给定一棵树，若干个点可以选择，选择其中 $m$ 个点，使得其中 最远的两个点距离最小。$n \le 3000$ 。

- 一眼二分答案（距离），check怎么写？

- 考虑树形 $dp$ ，$dp_{u,i}$ 表示以 $u$ 为根的子树内，选择了 $i$ 个点，距离最远的一个点的距离。

- 很难转移，考虑状态结果互换。

- $dp_{u,i}$ 表示以 $u$ 为根的子树，距离最远的一个点的距离是 $i$ ，最多能选择多少个点。 

- 转移： $dp_{v,k}\to dp_{u,max(k,j)}\ $ ，具体地， $j$ 枚举最长距离， $k$ 枚举子树的距离，即 $mid-$

# 数论!

# 同余

$a=b\pmod{M} \iff (a-b)=0\pmod{M}\iff M \mid a-b$ 。

同余式满足加减乘，次方，但是不满足除法。

# $gcd$

- 辗转相除法，我们有
  
  $$
  \gcd(a,b)= \gcd(b,a \bmod b)
  \\
  特殊的,\gcd(a,0)=a
  $$
  
  证明：
  
  > 设 $c=a\bmod b$ ，则有 $a=k\times b+c$。
  >
  > 设 $d\mid a$ ，$d \mid b$ ，则有 $c=a-bk\ ,\ \frac{c}{d}=\frac{a}{d}-\frac{b}{d}k$ 。
  >
  > 因为右边是整数，所以左边是整数，$d \mid c$ ，而且 $d$ 还是两者公约数。实际上，写成 $\gcd(a,a\bmod b)$ 也是对的，但是没有什么卵用罢了。
  >
  > 光证了必要性。 

## __exgcd

- 目的是求解 $ax+by=\gcd(a,b)$ 的一组解，或判定无解。

- 而对于更常见的 $ax+by=c$ 的形式，其实只需要将 $a,b$ 变一下就行了。

- $$
  ax_1+by_1=\gcd(a,b)
  \\
  bx_2+(a\bmod b) y_2=gcd(b,a\bmod b)
  \\
  \to ax_1+by_1=bx_2+(a\bmod b)y_2
  \\
  ax_1+by_1=bx_2+(a-\lfloor {\frac{a}{b}} \rfloor*b)y_2
  \\
  ax_1+by_1=ay_2+b(x_2-\lfloor \frac{a}{b}\rfloor y_2)
  \\
  \therefore x1=y2,y1=x_2-\lfloor \frac{a}{b}\rfloor y_2
  $$

  得到新的 $x_2,y_2$ 后带入递归求解，直到 $b=0,\gcd=a$ 时，返回 $x=1,y=0$ 。（$y$ 实际上可以是任何数） 

  ```cpp
  int Exgcd(int a, int b, int &x, int &y) {
    if (!b) {
      x = 1;
      y = 0;
      return a;
    }
    int d = Exgcd(b, a % b, x, y);
    int t = x;
    x = y;
    y = t - (a / b) * y;
    return d;
  }
  ```

  
  
  ## 裴（pei）蜀定理
  
  二元一次方程有解的定理，$ax+by=c$ 有（整数）解的充要条件是 $\gcd(a,b) \mid c$ 。
  
  反过来，$\exist \ x,y \in Z, ax+by=\gcd(a,b)$ 。
  
  证明比较复杂，/fad.
  
  一个进一步结论：
  
  - 设自然数 a、b 和整数 n。a 与 b 互素。考察不定方程：$ax+by=n$
  
    其中 x 和 y 为自然数。如果方程有解，称 n 可以被 a、b 表示。
  
    记 $C=ab-a-b$ 。由 a 与 b 互素，C 必然为奇数。则有结论：
  
    **对任意的整数 n，n 与 n-C 中有且仅有一个可以被表示。**
  
  一个小例题：CF510D
  
  - 如何才能无限jump？
  
  - 当前位置是 y , l[i] , y=y+x[i] * l[i] +x[j] * l[j] ； （x可能为负数
  
  - 使得m能够取遍所有 gcd ，故其gcd 为1，考虑dp 选前 i 个数，目前gcd =j 的 最小代价。
  
  ### 二元一次方程和不定方程的关系
  
  $ax+by=c \pmod P $
  
  $ax =c \pmod {P} \to ax=k*P+c \pmod{P}$ 。
  
  $\therefore ax+by=c \pmod P \iff ax+kP=c \pmod{P}$ 

# 费马小定理

内容：

$a^{p-1} =1 \pmod{p} \iff a^p =a \pmod{p}$ 

证明：

- 构造一序列 $A={1,2,3,...p-2,p-1}$

- 构造第二个序列  $ B=a,2a,3a,...,(p-2)a,(p-1)a$

- 其中 B 在膜意义下互不相同，因此构成一个完整剩余系。证明：

  > $ma=na \pmod{p}，m\neq n$
  > 则有 $(m-n)a=0\pmod{p} \to p\mid (m-n)a$
  > $\because \gcd(a,p)=0 \therefore p\mid(m-n)$
  > $\because m,n\le p-1  \to m=n。矛盾$
  >
  > 

  

  

- 故有 $\prod A_i=\prod B_i\pmod{p}$

- $$
  (p-1)!=(p-1)! \times a^{p-1} \pmod{p}
  \\
  p\mid (p-1)!\times (1-a^{p-1}) 
  $$

  显然，$p$ 不可能是 $1$ 到 $p-1$ 内任何一个数的因数，$\to p\mid(1-a^{p-1})$
  $$
  (1-a^{p-1})=0\pmod{p}
  \\
  a^{p-1}=1 \pmod{p}
  $$
  证毕。

  

# 乘法逆元

定义 $a$ 在模 $p$ 意义下的逆元 $x$ ，满足 $ax=1\pmod{p}$。

$exgcd$ 怎么求？$ax+py=1$ ，求解出 $x$ 即可，要求 $\gcd(a,p)=1$ 。

根据费马小定理，$a^{p-1}=1\pmod{p}$ ，有 $x=a^{p-2}$ ，要求 $p \in Prime$ 。

以上两种方法复杂度均为 $\log$ 。

- 线性求 $1$ 到 $n$ 的逆元？

  > 设序列 a ，b为a的逆元
  >
  > $c_i=\prod a_i$ ，我们 $\log$ 求出 $d=c_n^{-1}$
  >
  > $d \times c_{n-1}=c_{n-1}^{-1}\times a_n^{-1}*c_{n-1}=a_n^{-1}=b_n$
  >
  > 这样我们就求出了 $b_n$。
  >
  > 令 $d'=d\times a_n=c_{n-1}^{-1}$ ，循环往复即可求出所有逆元。





# 数论

> 如果把实数放在膜意义下进行运算，充分利用同余性质，可以使实数运算变为整数结果。

## 同余方程

$Ax===B(\mod  m) $ 

- 裴蜀定理

  二元一次方程组有解的定理

  $ax+by=c\\ ex+dy=f$   1个解 or 无解？

- 何为无解？

  - 矛盾

- ax+by=c ：3x+y=4，无数解

  - 2x+2y=1 ，无解

- 定理内容：$ax+by=p$ 有解的充要条件 ： $gcd(a,b)|p$ 。

  - 扩展？
  - $..$

- 必要性证明？

  - $gcd(a,b)|a$ ，$gcd(a,b)|b$ 推出 $gcd|a+b | ax+by=m$

- 充分性

  - 设 P=k*gcd,ax+by=gcd *k 
  - 即证明 ax1+by1=gcd(a,b)
  - $d\times x2+e\times y2=gcd(d,e)$ 
  - let d=b,e=a%b,
  - 则有 $b\times x_2 +(a \mod b) \times y2=gcd(b,a\mod b )=gcd(a,b)=ax1+by1$
  - 不断辗转相除，最终
  - $gcd\times xn+0*yn=gcd$ ，so $x_n=1$ 
  - 后面有点复杂，再说

- - 

- 和同余方程的关系？

  - $Ax=B\mod M$ 等价 Ax+my=B

- 调正解？

  - x1=x0+$\frac{b}{gcd(a,b)}$ 

逆元

- 膜意义下的除法问题，x的逆元a满足 $ax=1\mod m$

- 根据裴祖定理，有逆元的条件是 gcd(a,m)=1 。可以拓展欧几里得。跑起来最快，

- 费马小定理：若 m 为素数。

- $gcd(a,m)=1$ ，那么 $a^{m-1} =1 \mod m$ 。

- m 不是质数？欧拉定理。

- 线性求逆元

  - 知道 `a[1] a[2] ...` ，`b[1] b[2] b[3]...` b为a逆元
  - 令 `c[i]=a[1]*a[2]*...*a[i]` 这部分可以前缀积， `c[n]` 的逆元 `d`使用快速幂求出来。
  - `d=b[1]*b[2]*...` ，则  `b[n]=d*c[n-1]` ，
  - `d=d*a[n]` ，以此循环，便得到了全部的 `b[i]`

  

  扩展中国剩余定理：n 个同余方程。求一个 x 满足所有解

  - x=a1%m1
  - x=a2%m2
  - /..../
  - x=A%m
  - A=? M=lcm(m1,m2,m3,,,) 
    - 感性理解，a%b=a%k倍的b%b
  - A？
  - x+m1y1=a1
  - x+m2y2=a2
  - 怎么解？
  - m1y1-m2y2=(a1-a2)
  - 得到一个 y1,带回去就有 x=x0
  - A=x0

P3868

- 

P4774

把带系数的同余方程，转换成不带系数的怎么做？

转换成二元方程，找出特解，求出通解，再转换成不定方程。



欧拉定理

>  if gcd(a,m) =1 ,then a^phi(m) = 1 mod m
>
>  phi(p) = p-1 

- 主要用途是对指数取模。

阶

 满足 $a^n=1 \mod m$ 的最小正整数 $n$ 称为 a %m 下的阶，记作 $ord_m(a)$

- 性质 : a,a^2,a^3,...a^ord 膜 m 下 不同余
  - 可以把阶理解成循环节 。a^ord=1，故a^{ord+1} =a。。循环
- 原根 ：gcd(g,m)=1 ，且 ord_m(g)=phi(m) ，那么g 就是 m 的 原根。
- m 是 质数时，ord=m-1，g^0 ,g^1,...g^(m-2) 是 膜 m 的所有数字！！
- $log_g N \mod M=?$
- 原根存在定理：

BSGS

卢卡斯定理 ：

- n很大，p很小的组合数。 $\binom{n}{m}=\binom{n/p}{m/p}\times\binom{n\%p}{m\%p}\mod p$

- 扩展卢卡斯：p不是质数。

- 对每一个质因子做卢卡斯，再用中国剩余定理合并。
- 问题在于分解出的不一定是单纯的质数 $p$ ，可能是 $p^k$ 。



扩展欧拉定理



数论函数

- 

关系

- 卷 $I$ 是前缀和，卷 $\mu$ 是差分
  $$
  \mu * I=e
  \\
  \sum
  $$



杜教筛

- 令 S(n)= $\sum f(i)$
- 特别性质：能够构造出 G(n)
- 