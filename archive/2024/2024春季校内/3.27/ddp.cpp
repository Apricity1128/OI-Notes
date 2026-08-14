#include <bits/stdc++.h>
#define int long long
#define db if(0)
#define il inline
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
struct Mat {
	int a[3][3];
	Mat() {
		memset(a,0x3f,sizeof a);
	}
	int * operator [] (int b) {
		return a[b];
	}
	Mat	operator * (Mat b) {
		Mat c;
		for(int i=1;i<=2;i++) {
			for(int j=1;j<=2;j++) {
				for(int k=1;k<=2;k++) {
					c.a[i][j]=min(c.a[i][j],a[i][k]+b.a[k][j]);	
				}
			}
		}
		return c;
	}
};const int N=1e5+545;
vector<int>s[N];
int dep[N],siz[N],f[N],son[N],id[N],dfn[N],top[N],dp[N][2];
void dfs1(int x,int fa) {
	dep[x]=dep[fa]+1,siz[x]=1,f[x]=fa;
	int maxson=-1;
	for(int y:s[x]) {
		if(y==fa) continue;
		dfs1(y,x);
		siz[x]+=siz[y];
		if(siz[y]>maxson) {
			maxson=siz[y];son[x]=y;
		}
	}
}
int cnt;
void dfs2(int x,int topf) {
	top[x]=topf;
	id[x]=++cnt;dfn[cnt]=x;
	if(!son[x]) return ;
	dfs2(son[x],topf);
	for(int y:s[x]) {
		if(y==f[x]||y==son[x]) continue;
		dfs2(y,y);
	}
}
int v[N];
void dfs3(int x,int fa) {
	dp[x][1]=v[x];
	for(int y:s[x]) {
		if(y==fa) continue;
		dfs3(y,x);
		dp[x][0]+=dp[y][1];
		dp[x][1]+=min(dp[y][0],dp[y][1]);
	}
}
Mat trans[N];
const int inf=1e9+7;
namespace seg{
	Mat t[N*4];
	#define ls(x) (x<<1)
	#define rs(x) (x<<1|1)
	#define mid (l+r>>1)
	inline void push_up(int p) {
		t[p]=t[ls(p)]*t[rs(p)]; 
	}
	void build(int p,int l,int r) {
		if(l==r) {
			int x=dfn[l];
			int g0=0,g1=v[x];
			for(int y:s[x]) {
				if(y==f[x]||y==son[x]) continue;
				g0+=dp[y][1],g1+=min(dp[y][0],dp[y][1]);
			}
			t[p][1][1]=inf,t[p][1][2]=g0;
			t[p][2][1]=t[p][2][2]=g1;
			trans[l]=t[p];
			return ;
		}
		build(ls(p),l,mid);build(rs(p),mid+1,r);push_up(p);
	}
	void update(int p,int l,int r,int x) {
		if(l==r) {
			t[p]=trans[l];return ;
		}
		if(x<=mid) update(ls(p),l,mid,x);
		else update(rs(p),mid+1,r,x);
		push_up(p);return ;
	}
	Mat query(int p,int l,int r,int nl,int nr) {
		if(nl<=l&&r<=nr) {
			return t[p];
		}
		Mat res;
		if(nr<=mid) return query(ls(p),l,mid,nl,nr);
		if(nl>mid) return query(rs(p),mid+1,r,nl,nr);
		return  query(ls(p),l,mid,nl,nr)*query(rs(p),mid+1,r,nl,nr);
	}
} 
int fot[N];
int n,m;
int qry() {
	Mat t=seg::query(1,1,n,id[1],id[fot[1]]);
	return min(t[1][2],t[2][2]); /**/
}	
void upd(int x,int k) {
	trans[id[x]][2][1]-=v[x]-k,trans[id[x]][2][2]-=v[x]-k,v[x]=k;
	while(x) {
//		cout<<top[x]<<endl;
		Mat las=seg::query(1,1,n,id[top[x]],id[fot[top[x]]]);
		seg::update(1,1,n,id[x]);	
		Mat cur=seg::query(1,1,n,id[top[x]],id[fot[top[x]]]);
//		cout<<"?\n";
		x=f[top[x]];
		trans[id[x]][1][2]+=cur[2][2]-las[2][2];
		trans[id[x]][2][1]+=min(cur[2][2],cur[1][2])-min(las[2][2],las[1][2]);
		trans[id[x]][2][2]=trans[id[x]][2][1];
	}
}
int query(int x,int k) {
	int v1=v[x];
	upd(x,k);
	int res=qry();
	return res;
}
signed main(){
	//fil();
	n=read(),m=read();
	int sum=0;
	for(int i=1;i<=n;i++) v[i]=read(),sum+=v[i];
	for(int i=1;i<n;i++) {
		int u=read(),v=read();s[u].push_back(v);s[v].push_back(u);
	}
	dfs1(1,0);dfs2(1,1);dfs3(1,0);
	seg::build(1,1,n);
	for(int i=1;i<=n;i++) {
		int c=i;if(top[i]!=i) continue;
		while(c) fot[i]=c,c=son[c];
	}
	for(int i=1;i<=m;i++) {
		int x=read(),y=read();
		sum-=v[x];
		sum+=y;
		printf("%lld\n",sum-query(x,y));
	}
	return 0;
}
