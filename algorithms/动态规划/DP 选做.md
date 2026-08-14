# Part1. 凸性相关内容

## P3642 [APIO2016] 烟火表演 【slope trick】【树形dp】【左偏树】

> 给定一棵树，边有边权，你可以花费 $|x-w|$ 的代价将一条原本权值为 $w$ 的边修改为 $x$ ，找出一种花费最小的方案，使得每个叶子到根的距离相等。

不难想到树形 dp ，$dp[u][s]$ 表示以 $u$ 为根的子树的叶子到 $u$ 的距离都是 $s$ 的花费，

$$
dp[u][s]=\sum \min_i\{ dp[v][s-i]+|{w-i}|\} 
$$

对于叶子节点来说，就只剩下绝对值一项了。显然，只带绝对值的函数（ 关于 $s$ ）是一个下凸函数。

下凸函数的`(min,+)` 卷积仍然是下凸的，所以 $dp_u$ 就是一个下凸函数。

这样写还是不大美观，我们可以先看 $dp'[v][s]=\min dp[v][s-i]+|w-i|$ ，合并后面再说。

因为 $i$ 是我们自己控制的，我们需要分类讨论，深入研究怎样才能使新的 dp 值尽可能小。

不妨设 $(u,v)$ 边权为 $w$ ， $dp_v$ 函数图像的最小值区间（即斜率为 $0$ ）为 $[L,R]$ ，显然，$L$ 有可能等于 $R$ ，这里一会再说，不需要特殊处理。

- 如果 $s\le L$ ，那么 $dp'[v][s]=dp[v][s]+w$ 是最优（不劣）的。因为考虑图像上 $s\le L$ 的部分斜率都 $\le -1$ ，而改变一次 $w$ 的收益最多只是 $1$ ，所以不妨 $w$ 根本就不变了。形式化的： $ dp[v][s-i]-dp[v][s]\ge |w-i|-w$  。
- 如果 $s\in(L,L+w)$ ，上一条告诉我们 $dp[v][s-i]$ 的影响更大，所以我们需要优先保证其能取到最小值，再使得 $|w-i|$ 尽可能小，即 $s-i=L$ 时，$dp'[v][s]=dp[v][L]+w+L-s$  。（ $i=s-L,w-i=w+L-s>0$ ）
- 如果 $s\in[L+w,R+w]$ ，一定可以取得最小值，即 $i=w$ 时，$dp'[v][s]=dp[v][L]$ 。
- 如果 $s>R+w$ ，那么类比第一条，需要让 $s-i=R$ ，即 $dp'[v][s]=dp[v][R]+s-w-R$ （ $i=s-R,w-i=w+R-s<0$ ）

放在图像上来看，相当于将 $\le L$ 的部分向上平移 $w$ ，先将 $[L,R]$ 向右平移 $w$ ，再将 $(L,L+w)$ 改为一条斜率为 $-1$ 的线段。$>R+w$ 的部分改为一条斜率为 $+1$ 的直线。可用初中数学知识验证。这样的分析过程被称作 `slope trick` 。

那么，我们肯定用一个数据结构维护每个拐点的横坐标。能够支持删除最大的若干个正斜率拐点，删除两个斜率为 $0$ 的拐点，插入一个斜率为 $-1$ 的拐点，插入两个斜率为 $0$ 的拐点。插入一个斜率为 $+1$ 的拐点。（注意顺序）容易发现，设当前节点儿子个数为 $deg[v]$ ，则删除的正斜率拐点个数为 $deg[v]-1$ ，因为每个儿子都只有一个正斜率拐点。

别忘了 $dp[u][s]=\sum dp'[v][s]$ ，就是若干个数据结构合并的过程。综上，选择可并堆（大根堆）是最好的。

最后怎么输出答案？我们需要得到根节点斜率为 $0$ 区间的纵坐标。注意到 $dp[rt][0]$ 就是所有边的和。如果相邻两个斜率的差都是 $1$ ，那么答案就是 $dp[rt][0]-1-2-3...-L$ ， 但是相邻两个斜率的差不确定。注意到如果我们合并的时候不对相同的斜率去重，重复几次就相当于当前斜率减左边一个斜率的差是多少，就能保证可并堆相邻两个元素之间斜率的差为 $1$ 。对于 $L=R$ 的情况也是这样，如果 $L=R$ 则说明左边斜率是 $-2$ 。

[代码](https://www.luogu.com.cn/record/147326878)

```cpp
#include <bits/stdc++.h>
#define ll long long
#define db if(0)
#define il inline
using namespace std;
ll read(){
	char c=getchar();ll h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("1_02.in","r",stdin);
//	freopen("array.out","w",stdout);
}
const int N=6e5+500;
namespace heap{
	int cnt=0;
	struct heap{
		int ls,rs;
		ll val;
		int fa,dist;
	}t[N];
	#define ls(x) t[x].ls
	#define rs(x) t[x].rs
	int merge(int a,int b) {
		if(!a||!b) return a+b;
		if(t[a].val<t[b].val) swap(a,b);
		rs(a)=merge(rs(a),b);
		if(t[ls(a)].dist<t[rs(a)].dist) swap(ls(a),rs(a));
		t[a].dist=t[rs(a)].dist+1;
		return a;
	}
	void pop(int &x) {
		x=merge(ls(x),rs(x));
	}
	int new_node(ll k) {
		t[++cnt].val=k;return cnt;
	}
}
using namespace heap;
int rt[N],deg[N],f[N];
ll w[N];
signed main(){
//	fil();
	int n=read(),m=read();
	ll ans=0;
	for(int i=2;i<=n+m;i++) {
		f[i]=read();
		w[i]=read();
		ans+=w[i];
		deg[f[i]]++;
	}	
	for(int i=n+m;i>1;i--) {
		ll L=0,R=0;
		if(i<=n) {
			for(int j=1;j<=deg[i]-1;j++) pop(rt[i]);
			R=t[rt[i]].val;pop(rt[i]);
			L=t[rt[i]].val;pop(rt[i]);	
		}
		rt[i]=merge(rt[i],merge(new_node(L+w[i]),new_node(R+w[i])));
		rt[f[i]]=merge(rt[f[i]],rt[i]);
	}
	for(int i=1;i<=deg[1];i++) pop(rt[1]);
	while(rt[1]) {
		ans-=t[rt[1]].val,pop(rt[1]);
	} 		cout<<ans<<endl;	

	return 0;
}
```

### Summary

1. 问题的研究对象是最优化树上方案，可以想到dp。
2. 绝对值可以想到凸性相关，然后结合 `(min,+)` 卷积的性质。
3. 维护最小值区间有些太 tricky 了，没做过根本想不到。

## [ICPC Nanjing2023 D Red Black Tree - Problem - QOJ.ac](https://qoj.ac/contest/1435/problem/7736?v=1) 【树形dp】【闵可夫斯基和】【长链剖分】

> 给定一棵红黑树，你需要对每个 $u$ 求出以 $u$ 为根的子树，每个叶子到 $u$ 的黑点都相等 的最小修改数量。$n\le 10^6$ 。

首先考虑 dp ，设 $dp_{u,x}$ 表示 每个叶子到 $u$ 的黑点个数都为 $x$ 的最小修改数，则转移有：
$$
dp[u][x]=\min_{i=0,1}(g[u][i]+\sum dp[v][x-i])
$$
其中，$g[u][0/1]$ 分别表示将 $u$ 变为 红点/黑点 的代价。

显然这是个卷积的形式，很难不联想到 【APIO烟火晚会】，更进一步，$g[u]$ 显然是有凸性的，则凸函数的 `(min,+)` 卷积依然是凸函数。

凸函数分析方法：维护差分数组 $h[u]=\{dp[u][1]-dp[u][0],dp[u][2]-dp[u][1],... \}$ ，因为要求最小值，所以只需保留前若干项 $<0$ 的值即可。

因此答案为 $dp[u][0]+\sum_{h[u][i]<0} h[u][i]$ 。前者就是子树黑节点个数。后者就是所有儿子相同位置的差分数组之和。

直接合并所有儿子的差分数组，这个过程实际是 $O(n)$ 的，考虑 $x$ 的上限为所有子节点的最大深度 $+1$，低于长链剖分的 $O(n)$。 

再根据闵可夫斯基和，根据 $u$ 的颜色插入 $\Delta g=1/-1$ 即可。 直接用 `multiset` 维护可以通过，事实上，由于维护的是 $+1/-1$ ，用 `vector` 也可以线性做。

## [ICPC Nanjing 2022 H Factories Once More - Problem - QOJ.ac](https://qoj.ac/problem/5421) 【树形dp】【闵可夫斯基和】【平衡树】

> 给定一个 $n$ 个点的树，无向边，有边权，选一个大小为 $S$ 的子集，最大化 $\sum_{i\in S,j\in S} dis(i,j)$ 。
>
> $n\le10^5$ 。From NFLS。

一开始怎么想到 DP 呢？

设 $dp_{u,i}$ 表示 $T(u)$ 选 $i$ 个点的答案。则 $dp_{u,i}=\max_{j\le i}\{dp_{u,i-j}+dp_{v,j}+w\times j \times (k-j) \}$ 其中 $w$ 是 边 $(u,v)$ 的权值。 

贡献函数 $h=-wj^2+wjk$ 是二次函数具有凸性，则可以使用闵可夫斯基和转移。

用 Splay 维护差分数组，打 tag 来进行加等差数列。



#  Part2.整体dp

## PKUWC2018 Minimax 【整体dp】

> 给定一棵二叉树，叶子节点有权值，**权值两两不同**。定义一个非叶子节点的权值为：
>
> $p_x$ 的概率为子节点权值最大值，$1-p_x$ 的概率为子节点权值最小值。
>
> 求根节点所有可能的权值： $\sum i \times v_i \times D_i^2$ ，其中 $v_i$ 是第 $i$ 小的权值大小， $D_i$ 的其概率。
>
> $n\le10^5$ 。

显然可以离散化叶子的权值，而且二叉树的性质保证了每个叶子的权值都有可能被取到。

设 $f[x][i]$ 表示 节点 $x$ 取到 $i$ 的概率，不难可以列出转移方程：
$$
f[x][i]=p_x\times (f[l][i] \times \sum_{j<i} f[r][j]+f[r][i]\times \sum_{j<i} f[l][j])
\\+(1-p_x)(f[l][i]\times \sum_{j>i}f[r][j]+f[r][i]\times \sum_{j>i} f[l][j])
$$
其中 $l,r$ 分别表示左右儿子。如果没有则忽略。

至此我们已经有了 $O(n^3)$ 的多项式做法，直观想法是看看能否用数据结构优化。

四个 $\sum$ 均是前缀后缀和的形式，很符合数据结构特色，我们尝试把其扔到线段树上。

注意到一个关键信息，叶子权值两两不同，也就是说左儿子有的权值，右儿子一定没有。我们现在要处理的区间是 $[1,n]$ ，一定可以划分为若干段 $[l_i,r_i]$ 满足 $[l_i,r_i]$ 都还是左儿子特有或者右儿子特有，仔细一想发现这不就是 **线段树合并** 吗，每个叶子都是只有一条链的线段树，所以复杂度是正确的。

对于一个区间 $[l,r]$ ，不妨假设只有左儿子有，那么看起来处理这个式子非常麻烦。但是注意到 $\sum f[r][j]$ 是对于所有的 $[l,r]$ 相同的，其他的也同理。不过这样再用线段树算 $\sum$ 多一个 $\log$ ，但这是经典套路，扔参数里面就可以省掉了。

### Debug

线段树合并时，判断是否只有一个儿子有不能用 `if(!p||!q)` 呀 （哭笑）

### Summary

可以用线段树合并优化dp的特征？这种题太巧妙了，但限制又很多，可以看看【NOI2020】命运？



## NFLS 2.27 T3  [敢览求](http://www.nfls.com.cn:10611/discussion/problem/12579) 【整体dp】【Segment-beat】

> 给定一棵二叉树和 $p$ ，初始给定每个点 $(a_i,b_i)$ ，你可以执行以下两种操作：
>
> - 选择 $(x,k)$ ，使 $a_x=(a_x+k)\bmod  p,b_x=(b_x+k)\bmod k$ ；
> - 选择 $(x,k)$ ，使 $y\in T(x),a_y=(a_y+k)\bmod  p,b_y=(b_y+k)\bmod k$ ；
>
> 问至少多少次操作可以使每个点的 $a_i\ge b_i$ 。$n\le10^5,k\le10^9$ 。

看似非常不好做，但答案上界显然是 $n$ ，因为进行一次操作一一定可以使得一个点满足条件。

最优化问题考虑树形 $dp$ ，这里就需要用到树形 DP 的一定技巧：设计状态时可以设计子树外的信息，即：

$dp[x][i]$ 表示 $x$ 的祖先给 $x$ 的贡献（操作二）总和是 $i$，$T(x)$ 每个点都满足条件的最小操作数。

如果这个点在算上祖先链上的贡献后依然不满足条件，那么必然需要在这一步做一次单点加操作，考虑这一步是否再额外进行一次子树加操作，如果没有：
$$
dp[x][i]=[a_x+i<b_x+i\mod k]+\sum dp[y][i]
$$
如果这一步进行了一次子树加操作，
$$
dp[x][*]=1+\min_i\{ [a_x+i<b_x+i \mod k]+\sum dp[y][i] \}
$$
就是说因为 $k$ 是我们自行控制的，所以如果这一步打算进行子树加，则祖先链的影响就无所谓了。

所以这个操作可以理解为每个 $dp[x][i]$ 先做第一个式子，然后查询全局最小值 $mn$ ，每个点在和 $mn+1$ checkmin 一下。

对于 $[a_x+i<b_x+i\mod k]$ 这个式子，发现至多只有两个段是 $1$ ，区间修改用线段树维护即可。

对于后面的求和式子，就是线段树合并的基本操作。同时仍要维护全局最小值。

然后是取 $min$ 的操作，根据 `segbeat`，考虑差分的和 $\sum dp[x][i]-dp[x][i-1]$ ，这个和是 $O(n)$ 的，因为线段树区间加对它的贡献是 $O(1)$ 的，每次取min都会减少这个和，所以总共会进行 $O(n)$ 次有效的取 min。实现的话，记录一个最大值，然后对 最大值和最小值相等的区间整体加即可。

因为 $k$ 很大，而且要线段树合并。同时又有区间加法，懒标记不好做。我们用标记永久化即可，但并没有写过很多次。

~~被艾伦赵打败了我去~~

### Summary——

1. 树上最优化即使非常复杂，也应该想到树形dp
2. 如果状态不能仅限制在子树内，则可以尝试加入子树外状态。
3. 分析操作特殊性质，对取 min 等操作应该会有证明复杂度的突破点。
4. [高级算法指北——浅谈整体dp - 烟山嘉鸿 - 博客园 (cnblogs.com)](https://www.cnblogs.com/yanshanjiahong/articles/17825160.html)

### Debug

1. 标记永久化的标记忘放参数里了。

## P6773 [NOI2020] 命运 【整体dp】

> 给定一棵树，每一条边你都可以赋值为 $0/1$ ，有 $m$ 条限制 $(u,v)$ ，其中 $u,v$ 为祖先关系。表示这条路径上至少有一个 $1$ ，问满足所有限制的方案数。

如果 $m\le 15$ ，可以想到利用并查集+容斥 解决。这或许是pyyz经典问题。

给出非比寻常的条件，则应想到观察题目性质，不难想到，对于一个 $u$ ，$v$ 是其祖先。如果 $(u,v_1)$ 满足限制，则 $\forall v_i,dep[v_i]\ge dep[v_1]$ ，这样的 $(u,v_i)$ 都满足限制。

方案数问题，即使非常复杂，也应想到树形 dp。

$dp[u][i]$ 表示以 $u$ 为根的子树内，未满足的限制中上端点最深的深度是 $i$ 。答案即为 $dp[1][0]$ 。

$$
dp[u][i]=\sum_{j<dep[u]} dp[v][j]\times dp[u][i] + \sum_{j\le i} dp[v][j]\times dp[u][i]+\sum _{j< i} dp[u][j]\times dp[v][i]
$$
前缀和优化，则有：
$$
dp[u][i]=dp[u][i]\times g[v][dep[u]]+dp[u][i]\times g[v][i]+ g[u][i-1] \times dp[v][i]
\\
=dp[u][i]\times (g[v][dep[u]]+g[v][i])+dp[v][i]\times g[u][i-1]
$$
按照【Minimax】的套路，维护一个 区间和，区间乘法的线段树，用线段树合并的方式快速转移。

对于一个点 $u$ ，设这个点为下端点，上端点最深的点深度为 $dep$ ，则 $dp[u][dep]=1$ 。显然这样做权值线段树时空复杂度均正确。

具体的，当前一个线段树区间 $[l,r]$ 有一方 $v$ 为空，则对于这个区间所有 $dp[u][i]$ ，$(g[v][dep[u]]+g[v][i])$ 的值是相等的，按照套路我们放在参数 $g1$ 内（初始化为 $g[v][dep[u]]$ ） ，每次进行一次区间乘法。

有一方 $u$ 为空是类似的。

而如果是一个叶子 $[l,l]$ 双方都非空。则需要额外加上后面的 $dp[v][i]\times g[u][i-1]$ ，发现我们需要额外维护 $g2=g[u][i-1]$ ，在进行操作之后更新 $g2$ 就能达到 $[i-1]$ 的效果。

有一些细节问题，就是 $g2$ 加的时候应该是修改前的 $dp[u][i]$ ，需要提前存一下。

对于区间操作的线段树合并问题，常见的处理方式是标记永久化，见【NFLS-橄榄求】。但是注意到，对于乘法操作，如果直接下传tag也无妨。因为空儿子本身就是 $0$ ，乘以 任何数 仍然是 $0$ 。

### 思考

线段树合并时，什么时候用 `push_down()` 和 `push_up()` ，什么时候判定为 `if(!p||!q)` ，什么时候判定为 `if(!t[p].val)`。

### Code

```cpp
int merge(int u,int v,int l,int r,int &g1,int &g2) {
	//g1: g[v][sum]+\sum dp[v][i] ,g2: g[u][i-1]
	if(!u&&!v) return 0;
	if(!u) {
		g1=(g1+t[v].val)%mod;
		down(v,g2);
		return v;
	}
	if(!v) {
		g2=(g2+t[u].val)%mod;
		down(u,g1);
		return u;
	}
	if(l==r) {
		int tt=t[u].val;
		g1=(g1+t[v].val)%mod;
		down(u,g1);
		t[u].val=(t[u].val+t[v].val*g2%mod)%mod;
		g2=(g2+tt)%mod;
		return u;
	}
	push_down(u);push_down(v);
	t[u].ls=merge(t[u].ls,t[v].ls,l,mid,g1,g2);
	t[u].rs=merge(t[u].rs,t[v].rs,mid+1,r,g1,g2);
	push_up(u);push_up(v);
	return u;
}
vector<int>lim[N],s[N];
int n,m;
void dfs(int x,int fa) {
	dep[x]=dep[fa]+1;
	int maxdep=0;
	for(int z:lim[x]) maxdep=max(maxdep,dep[z]);
	update(rt[x],0,n,maxdep,1);
	for(int y:s[x]) {
		if(y==fa) continue;
		dfs(y,x);
		int g1=query(rt[y],0,n,0,dep[x]),g2=0;
		rt[x]=merge(rt[x],rt[y],0,n,g1,g2);
	}
}
```

## P3648 [APIO2014] 序列分割 【斜率优化】

简单分析可得顺序无关。
$$
dp[i]=\max \{dp[j]+(s[i]-s[j])\times (sum-s[i]) \}
\\
=dp[j]+s[i] \times sum-s[j]\times sum -s[i]^2 +s[i]s[j]
\\
-dp[j]+s[j]\times sum=s[i]s[j]-s[i]^2+s[i]\times sum -dp[i]
$$
其中 $K=s[i],X=s[j],b=-s[i]^2+s[i]\times sum -dp[i]$  ，用单调队列维护即可。

但是吧，这样是倒着做的。改成 $(s[i]-s[j])\times s[j]$ 就是正着了。

值得注意的是，`double ` 精度 `15` 位，而这个题精度要求在 `18` 位。所以能用 `ll` 就不要用 `db` ，求斜率还是考虑乘法吧。

## P4395 [BOI2003] Gem 气垫车

~~神仙题。~~

贪心地选 $1/2$ 是不对的。考虑两个菊花连起来。中间可以放一个2一个3,。

但是直觉告诉我们不会填很大的数。可以证明最多 $\log$ 。但显然开到 <10 也是能过的。

于是 $dp$ 做，复杂度 $O(n\log^2 n)$。	

## [NOIP2018D2T3] 保卫王国 【动态DP】

按照ddp的套路，用 $g$ 数组存轻儿子信息。我们有：
$$
dp[u][0]=g[u][0]+dp[ms][1]
\\
dp[u][1]=g[u][1]+\min(dp[ms][0],dp[ms][1
$$

$$
]) 
\\
g[u][0]=\sum _{v\ne ms} dp[v][1]
\\
g[u][1]=\sum _{v\ne ms} \min(dp[v][0],dp[v][1])+v[u
$$

于是，强制让一个点选 $or$ 不选，相当于修改这个点的 $dp$ 值为 $\infin $ or $-\infin$ ，最后的答案需要再加上。

写成矩阵形式即可。

同样是动态dp老生常谈的话题，即矩阵交换律的问题。通用解决的顺序是：转移矩阵 $\times$ 重儿子列向量 = 列向量；因为 `push_up` 的时候是左乘右，

另一个问题就是，为了避免一些错误。`(min,+)` 矩阵初始化矩阵的时候都 `memset(inf)` 了，但是这样就不能用这样的 `query()` 了：

```cpp
Mat query(int p,int l,int r,int nl,int nr) {
	if(nl<=l&&r<=nr) {
		return t[p];
	}
	Mat res; /*此处res应为单位矩阵（其他为res），且注意乘法顺序*/
	if(nl<=mid) res=res*query(ls(p),l,mid,nl,nr);
	if(mid<nr) res=res*query(rs(p),mid+1,r,nl,nr);
	return res;
}

```

这样实现比较方便：

```cpp
Mat query(int p,int l,int r,int nl,int nr) {
	if(nl<=l&&r<=nr) {
		return t[p];
	}	
	if(nr<=mid) return query(ls(p),l,mid,nl,nr);
	if(nl>mid) return query(rs(p),mid+1,r,nl,nr);
	return  query(ls(p),l,mid,nl,nr)*query(rs(p),mid+1,r,nl,nr);
}
```

## P2305 [NOI2014] 购票 【树上DP】【李超线段树】【树套树】【出栈序】

> 给定一棵树，每棵树有点权 $p_i,q_i,l_i$ 。边有边权。
>
> 定义一次跳跃 $(u\to v,u\in T(v))$ 的代价是 $dis(u,v)\times p_u+q_u$ ，且需要满足 $dis(u,v)\le l_u$ 。
>
> 你需要计算每个 $u\ne 1$ 到树根 $1$ 的代价。

方程有：
$$
dp[u]=\min\{-d_vp_u+dp_v+d_up_u+q_u\}
$$
其中前两项看作一次函数，即可用李超线段树维护。

具体而言，dfs退出一个节点的时候删除对应的直线 $(-d_u,dp_u)$，可持久化即可。

又因为有 $l_i$ 的限制，所以用线段树套李超树实现。都是动态开点，但是李超树不需要在叶子上保存信息。故时空复杂度 $O(n \log^2)$。空间有问题。

对于只有祖先有贡献的问题，可以用 **出栈序** 解决。

具体而言，提前预处理每个点的出栈序。那么需要回答的区间就是 $(id[v],id[u])$ ，其中 $v$ 是最浅满足 $l$ 的限制的 $u$ 的祖先。这样为什么是对的，因为**早于u被访问的兄弟不在这个区间内，晚于他被访问的兄弟还没有加进李超树里**。因此我们无需撤销李超树。空间复杂度少一个 $\log$ 。

所以其实李超线段树的撤销和合并还是有一定学问的。值得整理一下。

### Debug

1. 即使是动态开点李超树，也不要忘记在叶子节点处 `return` ，即：

   ```cpp
   void upd(int &p,int l,int r,int id) {
   	if(!p) {
   		return p=++cnt,t[p].v=id,void(); // Memory: O(n) 
   	}
   	if(calc(t[p].v,mid)>calc(id,mid)) swap(t[p].v,id);
   	if(l==r) return ;
   	if(calc(t[p].v,l)>calc(id,l)) upd(ls(p),l,mid,id);
   	else upd(rs(p),mid+1,r,id); /**/
   	
   }
   int qry(int &p,int l,int r,int x) {
   	if(!t[p].v) return inf; /*?*/
   	if(l==r) return calc(t[p].v,x);
   	int ans=calc(t[p].v,x);
   	if(x<=mid) ans=min(ans,qry(ls(p),l,mid,x));
   	else ans=min(ans,qry(rs(p),mid+1,r,x));
   	return ans;
   } 
   ```

2. 注意到上文要找的 $v$ ，需要满足 $v$ 是 $u$ 的祖先，因此进行二分查找的数组是类似栈的，需要回退。如何保证数组有序？注意到 $w>0$ 所以 $1\to u$ 的点的 $dep$ 一定是递增的。

### Code

感觉不难实现的代码调了一年。

````cpp
#include <bits/stdc++.h>
#define int long long
#define db if(0)
#define pii pair<int,int>
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("ticket4.in","r",stdin);
	freopen("data.out","w",stdout);
}
const int N=1e6+5;
int id[N];
int cnt,W[N];
pii w[N];
vector<int>s[N];
void dfs(int x,int fa) {
	for(int y:s[x]) {
		if(y==fa) continue;		W[y]+=W[x];
		dfs(y,x);
	}
	id[x]=++cnt;
}
int tot;
struct line{
	int k,b;
}l[N*20];
int calc(int id,int x) {
	return l[id].k*x+l[id].b;
}
struct tree{
	int ls,rs,v;
}t[N*30];
const int inf=1e18;
#define ls(x) (t[x].ls)
#define rs(x) (t[x].rs)
#define mid (l+r>>1)
void upd(int &p,int l,int r,int id) {
	if(!p) {
		return p=++cnt,t[p].v=id,void(); // Memory: O(n) 
	}
	if(calc(t[p].v,mid)>calc(id,mid)) swap(t[p].v,id);
	if(l==r) return ;
	if(calc(t[p].v,l)>calc(id,l)) upd(ls(p),l,mid,id);
	else upd(rs(p),mid+1,r,id); /**/
	
}
int qry(int &p,int l,int r,int x) {
	if(!t[p].v) return inf; /*?*/
	if(l==r) return calc(t[p].v,x);
	int ans=calc(t[p].v,x);
	if(x<=mid) ans=min(ans,qry(ls(p),l,mid,x));
	else ans=min(ans,qry(rs(p),mid+1,r,x));
	return ans;
} 
#undef ls
#undef rs
int rt[N*40];
int n;
#define ls(x) (x<<1)
#define rs(x) (x<<1|1)
void update(int p,int l,int r,int x,int id) {
	upd(rt[p],0,(1e6+10),id);
	if(l==r) {
		 return ;
	}
	if(x<=mid) update(ls(p),l,mid,x,id);
	else update(rs(p),mid+1,r,x,id);
}
int query(int p,int l,int r,int nl,int nr,int x) {
	if(nl>nr) return 0;
	if(nl<=l&&r<=nr) {
		return qry(rt[p],0,(1e6+10),x);	
	}
	int ans=inf;
	if(nl<=mid) ans=min(ans,query(ls(p),l,mid,nl,nr,x));
	if(mid<nr) ans=min(ans,query(rs(p),mid+1,r,nl,nr,x));
	return ans;
}
int b[N];
int L[N];
#define fi first
#define se second
int dp[N],p[N],q[N],dfn[N];
int m=0;
void work(int x,int fa) {
	b[++m]=W[x];
	dfn[m]=x;
	int v=dfn[lower_bound(b+1,b+1+m,W[x]-L[x])-b];
	dp[x]=query(1,1,n,id[x]+1,id[v],p[x])+W[x]*p[x]+q[x];
	l[++tot]=line{-1*W[x],dp[x]};
	update(1,1,n,id[x],tot);
	for(int y:s[x]) {
		if(y==fa) continue;
		work(y,x);
	}
	m--;
}
bool cmp(pii a,pii b) {
	return a.se<b.se;
}
int fa[N];
signed main(){
	n=read();
	int tt=read();
	for(int i=2;i<=n;i++) {
		fa[i]=read(),W[i]=read(),p[i]=read(),q[i]=read(),L[i]=read();
		s[fa[i]].push_back(i);
	}
	dfs(1,0);
	work(1,0);
	for(int i=2;i<=n;i++) printf("%lld\n",dp[i]);
	return 0;
}
````

### Summary

1. 问题的研究对象是树上最优方案，应该在思考 dp。
2. 出栈序相关的特点？用于清除兄弟节点的影响。感觉是很有前途的东西。
3. 动态开点李超线段树因为标记永久化，是可以做到 $O(n)$ 的空间复杂度的。

## [P1912 [NOI2009\] 诗人小G - 洛谷【决策单调性】

有 DP 方程
$$
f[i]=\min f[j]+|s[i]-s[j]+(i-j-L)|^P
$$
只需证明贡献函数 $calc=|s[i]-s[j]+(i-j-L)|^P$ 满足四边形不等式，其中 $s[i]$ 是字符串长度的前缀和显然是单增的，后一项 $(i-j-L)$ 



## DP of DP



