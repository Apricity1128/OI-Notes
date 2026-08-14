#include <bits/stdc++.h>
#define ll long long
#define int ll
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
	freopen("forward.in","r",stdin);
	freopen("forward.out","w",stdout);
}
int siz,n,m,Q,st,ed;
const int N=207,mod=45989;
int h;
struct mat{
	int a[N*2][N*2];
	mat() {
		memset(a,0,sizeof a);
	}
	void init() {
		for(int i=0;i<siz;i++) {
			a[i][i]=1;
		}
	}
	int * operator [] (int x) {
		return a[x];
	}
	mat operator * (mat b) const {
		mat c;
		for(int i=0;i<h;i++) {
			for(int j=0;j<siz;j++) {
				ll res=0;
				for(int k=0;k<siz;k+=8) {
					res=0;
					res+=(1ll*a[i][k]*b.a[k][j]);
					res+=(1ll*a[i][k+1]*b.a[k+1][j]);
					res+=(1ll*a[i][k+2]*b.a[k+2][j]);
					res+=(1ll*a[i][k+3]*b.a[k+3][j]);
					res+=(1ll*a[i][k+4]*b.a[k+4][j]);
					res+=(1ll*a[i][k+5]*b.a[k+5][j]);
					res+=(1ll*a[i][k+6]*b.a[k+6][j]);
					res+=(1ll*a[i][k+7]*b.a[k+7][j]);
					c.a[i][j]=(1ll*c.a[i][j]+res)%mod;
				}
			}
		}
		return c;
	}
	void print() {
		for(int i=0;i<h;i++) {
			for(int j=0;j<siz;j++) cout<<a[i][j]<<" ";
			cout<<endl;
		}
		return ;
	}
};
mat ksm(mat a,int b) {
	if(b==1) return a;
	mat s=ksm(a,b/2);s=s*s;
	if(b%2==1) s=s*a;
	return s;
}
mat trans[35];
vector<int>s[N];
int dp[22][N][N],g[N][N];
void work() {
	dp[0][st][0]=1;
	for(int i=1;i<=20;i++) {
		for(int u=1;u<=n;u++) {
			for(int v=1;v<=n;v++) {
				if(!g[u][v]) continue;
				for(int k=0;k<=n;k++) 
					if(k!=u&&g[v][k]) dp[i][u][v]=(dp[i][u][v]+dp[i-1][v][k])%mod;
			}
		}
	}
}
int deg[N];
signed main(){
//	fil();
int k;
	n=read(),m=read(),k=read()*2,st=read()+1,ed=read()+1;
	g[st][0]=1;
	for(int i=1;i<=m;i++) {
		int u=read()+1,v=read()+1;
		int t=++n;
		g[u][t]=g[t][u]=1;
		g[v][t]=g[t][v]=1;
		s[u].push_back(t);s[t].push_back(u);
		s[v].push_back(t);s[t].push_back(v);
		deg[u]++,deg[v]++;
		deg[t]+=2;
	}
	siz=n*2;h=siz;
	for(int y=1;y<=n;y++) {
		for(int x:s[y]) {
			trans[0][x-1][y-1]=1;
		}
		trans[0][y+n-1][y-1]=(-(deg[y]-1)+mod);
		trans[0][y-1][y+n-1]=1;
	}
	for(int i=1;i<=31;i++) trans[i]=trans[i-1]*trans[i-1];
	work();
	mat res;
	h=1;
	for(int i=0;i<n;i++) {
		int ans=0;
		for(int j=1;j<=n;j++) if(j!=(i+1)) ans=(ans+dp[1][i+1][j])%mod;
		res[0][i]=ans;
//		cout<<ans<<" ";
	}
//	cout<<endl;
mat tp=res;
	res[0][st-1+n]=1;
	tp=tp*trans[0];
	tp[0][st-1]=0;
//	tp=tp*trans[1];
//	tp=tp*trans[1];
//	tp.print();
	for(int i=1;i<=1;i++) {
		int ans=0;
//		res[0][st-1]=1;
		if(k<=2) {
			for(int j=1;j<=n;j++) if(j!=ed) ans=(ans+dp[k][ed][j])%mod;
			printf("%lld\n",ans);
			continue;
		}
//		k--;
//		k-=2;
//		res=res*trans[1];
//		res[0][st-1]=0;
		k-=2;
		for(int j=31;j>=0;j--) {
			if((1ll<<j)<=k) tp=tp*trans[j],k-=(1ll<<j);
		}
//		res.print();
		printf("%lld\n",tp[0][ed-1]);
	}
	return 0;
}
