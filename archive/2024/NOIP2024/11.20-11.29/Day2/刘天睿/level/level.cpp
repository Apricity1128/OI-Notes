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
	freopen("level.in","r",stdin);
	freopen("level.out","w",stdout);
}
const int N=82; /*100*/
ll f[N][N*N*N];
int mod;
signed main(){
	fil();
	int n=read(),k=read();
	int m=n*n*n;
	mod=read();
	f[0][0]=1;
	for(int i=1;i<=n;i++) {
		for(int j=0;j<=m;j++) {
			for(int t=0;t<=k;t++) {
				if(j>=t*i) f[i][j]=(1ll*f[i][j]+1ll*f[i-1][j-t*i])%mod;
			}
		}
	}
	for(int i=1;i<=n;i++) {
		int ans=0;
		for(int j=0;j<=m;j++) {
			ans=(ans+1ll*(k+1)*f[i-1][j]%mod*f[n-i][j]%mod)%mod;
		}
		cout<<(1ll*ans-1+mod)%mod<<"\n";
	}
	return 0;
}
