#include <bits/stdc++.h>
#define int long long
#define ll long long
#define db double
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("separate.in","r",stdin);
	freopen("separate.out","w",stdout);
}
const int N=1e5+555;
int v[N],c[N];
	namespace seg{
	int tree[N*4],tag[N*4];
	#define ls(x) (x<<1)
	#define rs(x) (x<<1|1)
	#define mid (l+r>>1)
	void push_down(int p,int l,int r){
		tag[ls(p)]+=tag[p],tag[rs(p)]+=tag[p];
		tree[ls(p)]+=tag[p]*(mid-l+1),tree[rs(p)]+=tag[p]*(r-mid);;
		tag[p]=0;
		return ;
	}
	void update(int p,int l,int r,int nl,int nr,int k) {
		if(nl<=l&&r<=nr) {
			tree[p]+=k*(r-l+1);tag[p]+=k;
			return;
		}
		push_down(p,l,r);
		if(nl<=mid) update(ls(p),l,mid,nl,nr,k);
		if(mid<nr) update(rs(p),mid+1,r,nl,nr,k);
		tree[p]=tree[ls(p)]+tree[rs(p)];
	}
	int query(int p,int l,int r,int nl,int nr){
		if(nl>nr) return 0;
		if(nl<=l&&r<=nr) {
			return tree[p];
		}
		push_down(p,l,r);
		int ans=0;
		if(nl<=mid) ans+=query(ls(p),l,mid,nl,nr);
		if(mid<nr) ans+=query(rs(p),mid+1,r,nl,nr);
		return ans;
	}
	#undef mid
}
int n;
namespace fk {
	const int SN=555;
	int sum[N],lft[SN],blk[N],tag[SN],stk[N],sz[SN],a[N],conv[SN][N];
	db calck(int x,int y) {
		return 1.00*(db)(sum[x]-sum[y])/(1.0*(x-y));
	}
	const int inf=-1e15+7;
	ll calc(int id,int x) {
		if(x==0||x==n+1) return -inf;
		return (x-lft[id]+1)*tag[id]+sum[x];
	}
	void build(int id) {
		int tot=0;
		stk[++tot]=lft[id];
		for(int i=lft[id]+1;i<=lft[id+1]-1;i++) {
			//insert(i,sum[i])
			while(tot>=2&&calck(stk[tot-1],stk[tot])<calck(stk[tot],i)) tot--;
			stk[++tot]=i;
		}
		sz[id]=tot;//record 
		stk[++tot]=n+1;  //stk[0]=0; avoid RE
		for(int i=0;i<=tot;i++) conv[id][i]=stk[i];
	}
	void rebuild(int x) {
		sum[lft[x]]=a[lft[x]];
		for(int i=lft[x]+1;i<=lft[x+1]-1;i++) {
			sum[i]=sum[i-1]+a[i];
		}
		build(x);
	}
	#define L(x) lft[blk[x]]
	#define R(x) lft[blk[x]+1]-1
	void modify(int x,int y,int k) {
		seg::update(1,1,n,x,y,k);
		if(blk[x]==blk[y]) {
			for(int i=x;i<=y;i++) a[i]+=k;
			rebuild(blk[x]);
			return ;
		}
		for(int i=x;i<=R(x);i++) {
			a[i]+=k;
		}
		rebuild(blk[x]);
		for(int i=blk[x]+1;i<=blk[y]-1;i++) {
			tag[i]+=k;
		}
		for(int i=L(y);i<=y;i++) a[i]+=k;
		rebuild(blk[y]);
		return ;
	}
	int search(int id) {
		int l=1,r=sz[id],mid,ans;
		while(l<=r) {
			mid=l+r>>1;
			int a=calc(id,conv[id][mid-1]),b=calc(id,conv[id][mid]),c=calc(id,conv[id][mid+1]);
			if(a<b&&b<c) {
				l=mid+1;
			}else if(a>b&&b>c) {
				r=mid-1;
			}else{
				return b;
			}
		}
	}
	int query(int x,int y) {
//		if(x>y) swap(x,y);
		int res=seg::query(1,1,n,1,x-1),ans=-inf; //
		if(blk[x]==blk[y]) {
			for(int i=x;i<=y;i++) {
				res+=a[i]+tag[blk[i]];
				ans=min(ans,res);
			}
			return ans;
		}
		
		for(int i=x;i<=R(x);i++) {
			res+=a[i]+tag[blk[i]];ans=min(ans,res);
		}
		for(int i=blk[x]+1;i<=blk[y]-1;i++) {
			ans=min(ans,res+search(i));res+=sum[lft[i+1]-1]+tag[i]*(lft[i+1]-lft[i]);
		}
		for(int i=L(y);i<=y;i++) {
			res+=a[i]+tag[blk[i]];ans=min(ans,res);
		}
		return ans;
	}
	void init() {
		int B=sqrt(n+1);
		int sn=(n+B-1)/B;
		for(int i=1;i<=n;i++) a[i]=-inf;
		for(int i=1;i<=n;i++) {
			blk[i]=(i-1)/B+1;
		}
		for(int i=1;i<=sn;i++) {
			lft[i]=(i-1)*B+1;
		}
		if(n%B) {
			lft[sn+1]=n+1;
		}
	}
}
using namespace fk;
void change(int x,int k) {
	modify(x,x,k);modify(x+1,x+1,-k);
}
void update(int x,int y,int k) {
	modify(x,x,k);modify(y+1,y+1,-k);
}
signed main(){
//	fil();
	n=10;
	change(3,2);
//	fk::init();
//	for(int i=1;i<=n;i++) a[i]=read();
//	int maxx=0,ans=0,cnt=0;
//	for(int i=1;i<=n;i++) {
//		if(a[i]>=maxx) {
//			maxx=a[i];
//			ans+=a[i];
//		}else{
//			c[i]=maxx;
//			v[++cnt]=i;
//		}
//	} 
//	
//	for(int i=1;i<=cnt;i++) {
//		cout<<i<<" :(i)\n";
////		for(int j=0;j<=n;j++) {
//			//j<a[v[i]]:dp[i+1][a[v[i]]]=min{dp[i][j]+a[v[i]] ,dp[i][a[v[i]]+c[v[i]] },dp[i+1][j]=dp[i][j]+c[v[i]]
//			//j>a[v[i]]:dp[i+1][j]=min{dp[i][j]+j,dp[i][j]+c[v[i]] }
//			// 					  =dp[i][j]+min( j,c[v[i]] )
//			//a[v[i]]<j<c[v[i]]: dp[i][j]+j;
//			//j>=c[v[i]] 	 	 dp[i][j]+c[v[i]]
//			//
//			int _av=min(a[v[i]],query(a[v[i]],a[v[i]])+c[v[i]]);
//			cout<<_av<<endl;
//			int left=c[v[i]];
//			change(a[v[i]],_av);
//			update(1,a[v[i]]-1,left);
//			modify(a[v[i]]+1,c[v[i]]-1,1);
//			update(c[v[i]],n,c[v[i]]); 
////			dp[i+1][max(a[v[i]],j)]=min(dp[i+1][max(a[v[i]],j)],dp[i][j]+max(a[v[i]],j));
////			dp[i+1][j]=min(dp[i+1][j],dp[i][j]+c[v[i]]);
////		}
//	}
//	int res=query(1,n);
//	cout<<ans+res<<endl;
	return 0;
}

