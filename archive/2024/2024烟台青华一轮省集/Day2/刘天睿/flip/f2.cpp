#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
const int N=2e5+500;
inline int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
int a[N],b[N];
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

