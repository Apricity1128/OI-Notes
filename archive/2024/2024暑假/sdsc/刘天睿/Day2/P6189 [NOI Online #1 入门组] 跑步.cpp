#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("tree.in","r",stdin);
	freopen("tree.out","w",stdout);
}
const int N=1e5+505,M=400;
int f[N],g[M][N];
int n,mod;
signed main() {
//	fil();
	n=read(),mod=read();
	int m=sqrt(n)+1;
	f[0]=1;
	for(int i=1;i<m;i++) {
		for(int j=i;j<=n;j++) {
			f[j]+=f[j-i];
			f[j]%=mod;
		}
	} 
	g[0][0]=1;
	for(int i=1;i<m;i++) {
		for(int j=i;j<=n;j++) {
			g[i][j]=(g[i][j-i])%mod;
			if(j>=m) g[i][j]=(g[i][j]+g[i-1][j-m])%mod;
		}
	} 
	int ans=0;
	for(int i=0;i<=n;i++) {
		int res=0;
		for(int j=0;j<m;j++) res=(res+g[j][n-i])%mod;
		ans=(ans+f[i]*res%mod)%mod;
	}
	cout<<ans<<endl;
	return 0;
}

