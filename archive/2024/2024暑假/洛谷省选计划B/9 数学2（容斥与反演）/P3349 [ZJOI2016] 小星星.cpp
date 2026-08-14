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
int n,m;
const int N=19;
int f[N][N],g[N][N];
vector<int>s[N];
int sgn(int x) {
	if(x%2==1) return -1;
	else return 1;
}
void dfs(int x,int fa,int S) {
	for(int y:s[x]) if(y!=fa) dfs(y,x,S);
	for(int j=1;j<=n;j++) {	
		f[x][j]=1;
		if((S&(1<<j-1))==0) continue;
		for(int y:s[x]) {
			if(y==fa) continue;
			int sum=0;
			for(int k=1;k<=n;k++) 
				if((S&(1<<k-1))&&g[k][j]) {
					sum+=f[y][k];
				}	
			f[x][j]*=sum;
		}
//		cout<<f[x][j]<<endl;
	}
}
signed main(){
//	fil();
	n=read(),m=read();
	for(int i=1;i<=m;i++) {
		int u=read(),v=read();g[u][v]=g[v][u]=1;
	}
	for(int i=1;i<n;i++) {
		int u=read(),v=read();s[u].push_back(v);s[v].push_back(u); 
	}
	int res=0;
	for(int s=0;s<(1<<n);s++) {
		memset(f,0,sizeof f);
		dfs(1,0,s);
		int ans=0;
		for(int i=1;i<=n;i++) ans+=f[1][i];
//		ans%=mod;
		res+=(sgn(n-__builtin_popcount(s))*ans);
//		res%=mod;
	}
	cout<<res<<endl;
	return 0;
}

