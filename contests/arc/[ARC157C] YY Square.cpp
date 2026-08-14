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
const int N=2050,mod=998244353;
int a[N][N],cnt[N][N],f[N][N],g[N][N];
char c[N][N];
signed main(){
//	fil();
	int n=read(),m=read();
	cnt[1][1]=1;
	for(int i=1;i<=n;i++) {
		scanf("%s",c[i]+1);
		for(int j=1;j<=m;j++) {
			if(c[i][j]=='X') a[i][j]=-1;
			else a[i][j]=1;
			cnt[i][j]+=cnt[i-1][j]+cnt[i][j-1];
			cnt[i][j]%=mod;
		}
	}
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=m;j++) {
			if(a[i][j]==-1) {
				f[i][j]=f[i][j-1]+f[i-1][j];
				g[i][j]=g[i-1][j]+g[i][j-1];
				f[i][j]%=mod;
				g[i][j]%=mod;
			}else {
				if(a[i-1][j]==1) {
					f[i][j]=f[i-1][j]+2ll*g[i-1][j]+cnt[i-1][j];
					g[i][j]=g[i-1][j]+cnt[i-1][j];
					f[i][j]%=mod;
					g[i][j]%=mod;
				}else{
					f[i][j]+=f[i-1][j];
					g[i][j]+=g[i-1][j];
					f[i][j]%=mod;
					g[i][j]%=mod;
				}
				if(a[i][j-1]==1) {
					f[i][j]+=f[i][j-1]+2ll*g[i][j-1]+cnt[i][j-1];
					g[i][j]+=g[i][j-1]+cnt[i][j-1];
					f[i][j]%=mod;
					g[i][j]%=mod;
				}else{
					f[i][j]+=f[i][j-1];
					g[i][j]+=g[i][j-1];
					f[i][j]%=mod;
					g[i][j]%=mod;
				}
			}
		}
	}
	cout<<f[n][m]<<endl;
	return 0;
}

