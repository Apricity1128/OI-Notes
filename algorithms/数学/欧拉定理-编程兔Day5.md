# 欧拉定理

### 欧拉函数

定义 $\phi(x)$ 表示 $\sum^{x-1} [\gcd(i,x)=1] $ ，特殊的，$\phi(p)=p-1$ 。

$\phi*I=Id$ ，也可以表示成 $\sum _{d\mid x} \phi(x)=n$ ，也就是  $\phi$ 的前缀和是 $n$ 。

$$
\gcd(k,n)=d\to \gcd(\frac{k}{d},\frac{n}d)=1

$$

设 $f(x)$ 表示  $\gcd(k,n)=x$ 中 $k$ 的个数，有  $n=\sum f(i)$ 。

我们发现 $f(x)=\phi(\frac{n}{x})$ ，从而 $n=\sum \phi(d)$

### 欧拉定理

若 $\gcd(a,m)=1$ ，有 $a^{\varphi(m)}=1 \pmod{m}$
