#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
const int N=1e6+5;
int a[N];
struct seg{
	#define ls(x) (x<<1)
	#define rs(x) (x<<1|1)
	#define mid (l+r>>1)
	int t[N*4],c[N*4];
	void push_up(int p) {
		t[p]=t[ls(p)]+t[rs(p)];
		c[p]=c[ls(p)]+c[rs(p)];
	}
	void update(int p,int l,int r,int x,int k) {
		if(k==0) return ;
		if(l==r) {
			t[p]+=k;
			c[p]+=(k>0?1:-1);
			return ;
		}
		if(x<=mid) update(ls(p),l,mid,x,k);
		else update(rs(p),mid+1,r,x,k);
		push_up(p);return ;
	}
	int query_cnt(int p,int l,int r,int nl,int nr) {
		if(nl<=l&&r<=nr) {
			return c[p];
		}
		int sum=0;
		if(nl<=mid) sum+=query_cnt(ls(p),l,mid,nl,nr);
		if(mid<nr) sum+=query_cnt(rs(p),mid+1,r,nl,nr);
		return sum;
	}
	int query(int p,int l,int r,int nl,int nr) {
		if(nl>nr) return 0;
		if(nl<=l&&r<=nr) {
			return t[p];
		}
		int sum=0;
		if(nl<=mid) sum+=query(ls(p),l,mid,nl,nr);
		if(mid<nr) sum+=query(rs(p),mid+1,r,nl,nr);
		return sum;
	}
}t;
int n,m;
struct node{
	char c;
	int u,v;
}ask[N];
int b[N],cnt;
signed main(){
	//fil();
	n=read(),m=read();
	for(int i=1;i<=m;i++) {
		char c=getchar();
		int u=read(),v=read();
		ask[i]=node{c,u,v};
		if(c=='U') {
			b[++cnt]=v;
		}else{
			b[++cnt]=v;
		}
	}
	sort(b+1,b+1+cnt);
	int tot=unique(b+1,b+1+cnt)-b-1;
	for(int i=1;i<=m;i++) {
		char c=ask[i].c;
		if(c=='U') {
			int k=ask[i].u,val=ask[i].v;
			int p=lower_bound(b+1,b+1+tot,a[k])-b;
			if(a[k]!=0) t.update(1,1,tot,p,-a[k]);
			int bval=lower_bound(b+1,b+1+tot,val)-b;
			a[k]=val;
			t.update(1,1,tot,bval,val);
		}
		if(c=='Z') {
			int c=ask[i].u,s=ask[i].v;
			int ss=lower_bound(b+1,b+1+tot,s)-b;
			if(t.query_cnt(1,1,tot,ss,tot)*s+t.query(1,1,tot,1,ss-1)>=c*s) {
				puts("TAK");
			}else{
				puts("NIE");
			}
		}
	}
	return 0;
}


