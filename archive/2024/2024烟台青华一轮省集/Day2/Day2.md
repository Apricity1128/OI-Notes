# Day2

## T1 flip 【决策单调性】【主席树】

> 给定一个数组，可以至多翻转 $k$ 个数的符号，即 $a_i\to-a_i$，对于每个 $k=1...n$ ，你要求出可能的最大前缀和是多少。$n\le10^5$ 。

如果我们固定一个前缀，则应翻转区间内最小的 $k$ 个负数。求区间（前缀）前 $k$ 小的数是容易主席树上实现的。

设 $f(x)$ 为至多翻转 $x$ 个的答案，可以感受到 $f(x)$ 有关于 前缀和结束位置的决策单调性。

因此可以决策单调性分治，加之主席树维护即可。

$dp[i][j]=\min dp[i-1][j-1]-a[i],dp[i-1][j]+a[i]$

### Code

````cpp
struct seg{
	struct tree{
		int ls,rs,cnt,val;
	}t[N*40];
	#define ls(x) (t[x].ls)
	#define rs(x) (t[x].rs)
	#define mid (l+r>>1)
	inline void push_up(int p) {
		t[p].cnt=t[ls(p)].cnt+t[rs(p)].cnt;
		t[p].val=t[ls(p)].val+t[rs(p)].val;
	}
	int cnt;
	void update(int &p,int pre,int l,int r,int x,int k) {
		p=++cnt;
		t[p]=t[pre];
		t[p].cnt++;
		t[p].val+=k;
		if(l==r) {
			return ;
		}
		if(x<=mid) update(ls(p),ls(pre),l,mid,x,k);
		else update(rs(p),rs(pre),mid+1,r,x,k);
	}
	int query(int p,int q,int l,int r,int k) {
		if(k<=0) return 0;
		if(t[q].cnt<=k) return t[q].val;
		if(l==r) {
			return min(k,t[q].cnt-t[p].cnt)*b[l];
		}
		int ans=0;
		if(t[ls(q)].cnt<=k) ans+=(t[ls(q)].val),k-=(t[ls(q)].cnt-t[ls(p)].cnt),ans+=query(rs(p),rs(q),mid+1,r,k);
		else ans+=query(ls(p),ls(q),l,mid,k);
		return ans;
	}
}t;
int rt[N],sum[N];
int n;
int ans[N];
void solve(int l,int r,int nl,int nr) {
	int val=-1e18,pos;
	if(l>r) return ;
	for(int i=nl;i<=nr;i++) {
		int _val=sum[i]-2*t.query(rt[0],rt[i],1,n,mid);
		if(_val>val) {
			pos=i;
			val=_val;
		}
	}
	ans[mid]=val;
	solve(l,mid-1,nl,pos);solve(mid+1,r,pos,nr);
}
signed main() {
	n=read();
	int cnt=0;
	for(int i=1;i<=n;i++) {
		a[i]=read();
		sum[i]=sum[i-1]+a[i];
		if(a[i]<0) {
			b[++cnt]=a[i];
		}
	}
	sort(b+1,b+1+cnt);
	int tot=unique(b+1,b+1+cnt)-b-1;
	for(int i=1;i<=n;i++) {
		if(a[i]>=0) rt[i]=rt[i-1];
		else{
			int x=lower_bound(b+1,b+1+tot,a[i])-b;
			t.update(rt[i],rt[i-1],1,n,x,a[i]);
		}
	}
	solve(0,n,0,n);
	for(int i=0;i<=n;i++) printf("%lld ",ans[i]);
	return 0;
}
````

### Summary

- 考场一直在写关于支持 区间加，后缀移位，单点历史最大值的数据结构。但分块水平显然远远不够，最后想出了复杂的根号重构做法，也有用分块链表实现。像这样非常没有前途的东西应该尽早放弃。
- 一些，显然的贪心策略，应该早于dp想到。

## T2 game 【贪心】【博弈论】【括号序列】

> 给定一个 01 序列，Alice 先手，每次拿一个 01子序列，即 $(i,j),a_i=0,a_j=1$ 。并删掉。Alice想多玩，Bob想少玩。求玩的轮数。

问题转换为括号序列问题。A希望保持合法，B希望破坏合法性。

B的策略就是删最左和最右的，显然这样对括号序列前缀和的破坏是最大的。

给一个序列，能否删完的条件：前 $2k$ 个左括号和后 $2k$ 个有括号匹配。

二分答案即可。