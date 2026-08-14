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
const int N=1e5+50,K=110;
int up[N],f[N][K][2][2],g[K][2][2],n,k;
const int mod=1e9+7;
vector<int>s[N];
void dfs(int x,int fa) {
	up[x]=1;
	f[x][0][0][0]=f[x][1][1][0]=1;
	for(int y:s[x]) {
		if(y==fa) continue;
		dfs(y,x);
		int nup=min(up[x]+up[y],k);
		for(int i=0;i<=up[x];i++) {
			for(int j=0;j<=up[y]&&i+j<=nup;j++) {
				for(int p1=0;p1<2;p1++) for(int q1=0;q1<2;q1++) 
					for(int p2=0;p2<2;p2++) for(int q2=0;q2<2;q2++) {
						if(!(p1||q2)) continue;
						int p3=p1,q3=q1|p2;
						g[i+j][p3][q3]=(1ll*g[i+j][p3][q3]+1ll*f[x][i][p1][q1]*f[y][j][p2][q2]%mod)%mod;
					}
			} 
		}
		for(int i=0;i<=nup;i++) {
			for(int p1=0;p1<2;p1++) for(int q1=0;q1<2;q1++) {
				f[x][i][p1][q1]=g[i][p1][q1];
				g[i][p1][q1]=0;
			}
		}
		up[x]=nup;
	}
	for(int i=0;i<=up[x];i++) for(int p1=0;p1<2;p1++) for(int q1=0;q1<2;q1++) g[i][p1][q1]=0;
}
int main(){
//	fil();
	n=read(),k=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read();s[u].push_back(v);s[v].push_back(u);
	}
	dfs(1,0);
	cout<<(f[1][k][1][1]+f[1][k][0][1])%mod<<endl;
	return 0;
}

