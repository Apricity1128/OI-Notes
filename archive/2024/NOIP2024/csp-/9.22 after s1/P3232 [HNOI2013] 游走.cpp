#include <bits/stdc++.h>
#define ll long long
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
#define db double
const db eps=1e-9;
int n,m;
const int N=550,M=125500;
db a[N][N],g[N],deg[N];
vector<int>s[N];
pii e[M];
pair<double,int> cnt[M];
void gaoxiao() {
	n--;
	for(int j=1;j<=n;j++) {
		int maxi=j;
		for(int i=j/*from j+1 or j*/;i<=n;i++) {
			if(fabs(a[i][j])>fabs(a[maxi][j])) maxi=i;
		}
		for(int k=1;k<=n+1;k++) swap(a[j][k],a[maxi][k]);
		if(fabs(a[j][j])<eps) return ;
		for(int i=1;i<=n;i++) {
			if(i==j) continue;
			db tmp=(a[i][j]/a[j][j]);
			for(int k=1;k<=n+1;k++) a[i][k]-=a[j][k]*tmp;
		}
	}
	for(int i=1;i<=n;i++) {
		g[i]=a[i][n+1]/a[i][i];
	}
	n++;
} 

int main(){
//	fil();
	n=read(),m=read();
	for(int i=1;i<=m;i++) {
		int u=read(),v=read();
		deg[u]++,deg[v]++;
		s[u].push_back(v);s[v].push_back(u);
		e[i].fi=u,e[i].se=v;
	}
	for(int i=1;i<n;i++) {
		for(int y:s[i]) {
			if(!(fabs(deg[i])<eps))a[i][y]=(1.00/deg[y]);
		}
		a[i][i]=-1;
		a[i][n]=0;
	}
	a[1][n]=-1;
	gaoxiao();
	for(int i=1;i<=m;i++) {
		int u=e[i].fi,v=e[i].se;
		cnt[i].fi=-((1.00/deg[u])*g[u]+(1.00/deg[v])*g[v]);
		cnt[i].se=i;
	}
	sort(cnt+1,cnt+1+m);
	db ans=0;
	for(int i=1;i<=m;i++) {
		ans+=(cnt[i].fi)*(1.0*i);
	}
	printf("%.3lf\n",-ans);
	
	return 0;
}
