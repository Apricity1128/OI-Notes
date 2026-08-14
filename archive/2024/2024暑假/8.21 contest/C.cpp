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
const int N=5e5+50,mod=998244353;
vector<int>s[N];
int ff[N],g[N];
struct Mat {
	int a[4][4];
	Mat() {
		memset(a,0,sizeof a);
	}
	void init() {
		a[0][0]=a[1][1]=a[2][2]=a[3][3]=1;
	}
	int * operator [] (int b) {
		return a[b];
	}
	Mat	operator * (Mat b) {
		Mat c;
		for(int i=0;i<=3;i++) {
			for(int j=0;j<=3;j++) {
				for(int k=0;k<=3;k++) {
					c.a[i][j]=(c.a[i][j]+a[i][k]*b.a[k][j]%mod)%mod;	
				}
			}
		}
		return c;
	}
	void print() {
		puts("print Matrix");
				for(int i=0;i<=3;i++) {
				
			for(int j=0;j<=3;j++) cout<<a[i][j]<<" ";
			cout<<endl;}
	} 
};
void dfs3(int x,int fa,int del) {
	ff[x]=1;g[x]=1;
	int cnt=0;
	for(int y:s[x]) {
		if(y==fa||y==del) continue;
		dfs3(y,x,del);
		cnt++;
	}
	for(int y:s[x]) {
		if(y==fa||y==del) continue;
		ff[x]=ff[x]*(ff[y]+g[y])%mod;
		g[x]=(g[x]+ff[y]+g[y]-1+mod)%mod;
	}
	cout<<"X:"<<x<<" "<<ff[x]<<" "<<g[x]<<endl;
	if(cnt==0) g[x]=1;
}
int dep[N],siz[N],f[N],son[N],id[N],dfn[N],top[N];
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
Mat trans[N];
namespace seg{
	Mat t[N*4];
	#define ls(x) (x<<1)
	#define rs(x) (x<<1|1)
	#define mid ((l+r)>>1)
	inline void push_up(int p) {
		t[p]=t[ls(p)]*t[rs(p)]; 
	}
	void build(int p,int l,int r) {
		if(l==r) {
			int x=dfn[l];
			int sumf=1,sumg=0;
			for(int y:s[x]) {
				if(y==f[x]||y==son[x]) continue;
				sumf=(sumf*(ff[y]+g[y])%mod);
				sumg=(sumg+(ff[y]+g[y]-1))%mod;
			}
			t[p][0][2]=sumf;
			t[p][2][2]=sumf;
			t[p][1][0]=t[p][1][1]=t[p][2][0]=t[p][2][1]=1;
			t[p][1][3]=t[p][2][3]=sumg+1;
			t[p][3][3]=1;
			trans[l]=t[p];
			cout<<x<<" ";
			trans[l].print();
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
		res.init();
		if(nl<=mid) res=query(ls(p),l,mid,nl,nr)*res;
		if(mid<nr) res=query(rs(p),mid+1,r,nl,nr)*res;
		return res;
	}
} 
int fot[N];
int n;
int qry() {
	Mat tmp;
	tmp.init(); 
//	tmp[0][0]=ff[1],tmp[1][0]=g[1],tmp[2][0]=ff[1]+g[1],tmp[3][0]=1;
	tmp[0][0]=1,tmp[1][0]=1,tmp[2][0]=2,tmp[3][0]=1;
	Mat t=seg::query(1,1,n,id[1],id[fot[1]]);
	for(int i=0;i<=3;i++) {
		for(int j=0;j<=3;j++) cout<<t[i][j]<<" ";
		cout<<endl;
	}
	return t[2][0]; /**/
}	
void MOD(int &x) {
	x=(x+mod)%mod;
}
void upd(int x,int k,int typ) {
	int tmp=(ff[x]+g[x])%mod;
	tmp=tmp*typ%mod;
	trans[id[x]][0][2]-=tmp;MOD(trans[id[x]][0][2]);
	trans[id[x]][1][3]-=tmp;MOD(trans[id[x]][1][3]);
	trans[id[x]][2][2]-=tmp;MOD(trans[id[x]][2][2]);
	trans[id[x]][2][3]-=tmp;MOD(trans[id[x]][2][3]);
	while(x) {
		Mat las=seg::query(1,1,n,id[top[x]],id[fot[top[x]]]);
		seg::update(1,1,n,id[x]);	
		Mat cur=seg::query(1,1,n,id[top[x]],id[fot[top[x]]]);
		x=f[top[x]];
		int t=(cur[0][2]-las[0][2]+mod)%mod;
		t=t*tmp%mod;
		trans[id[x]][0][2]+=t;
		trans[id[x]][1][3]+=t;
		trans[id[x]][2][2]+=t;
		trans[id[x]][2][3]+=t;
		MOD(trans[id[x]][0][2]);
		MOD(trans[id[x]][1][3]);
		MOD(trans[id[x]][2][2]);
		MOD(trans[id[x]][2][3]);
	}
}
int query(int x) {
	if(x==1) return 0;
//	upd(x,0,1);
	int ans=qry();
//	upd(x,0,-1);
	return ans;
}
signed main(){
//	fil();
	n=read();
	for(int i=1;i<n;i++)  {
		int u=read(),v=read();
		s[u].push_back(v);s[v].push_back(u);
	}
	dfs3(1,0,-1);
	dfs1(1,0);dfs2(1,1);for(int i=1;i<=n;i++) {
		int c=i;if(top[i]!=i) continue;
		while(c) fot[i]=c,c=son[c];
	}
	seg::build(1,1,n);
	cout<<ff[1]+g[1]<<endl;
	cout<<query(2)<<endl;return 0;
//	cout<<"!!!!"<<fot[1]<<endl;
//	return 0;
	int m=read();
	for(int i=1;i<=m;i++) {
		int del=read();
		if(del==1) {
			puts("0");continue;
		}
		printf("%lld\n",query(del));
	}
	return 0;
}

