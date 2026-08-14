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
const int N=3050,mod=1e9+7;
int f[N][N][2];
signed main(){
//	fil();
	int n=read(),m=read();
	f[0][0][1]=1;
	for(int i=1;i<=n;i++) {
		f[0][i][0]=1;
	}	
	for(int i=0;i<m;i++) {
		//all white
		(f[i+1][0][1]+=f[i][0][1])%=mod;
		(f[i+1][1][1]+=f[i][0][1])%=mod;
		
		//one black
		(f[i+1][0][1]+=f[i][1][0])%=mod;
		(f[i+1][1][1]+=f[i][1][0])%=mod;
		if(n>1)(f[i+1][1][0]+=f[i][1][0])%=mod;
		if(n==1) {
//			(f[i+1][1][0]+=f[i][1][0])%=mod;
			(f[i+1][1][1]+=f[i][1][1]*1%mod)%=mod;
			(f[i+1][0][1]+=f[i][1][1])%=mod;
		}
		for(int j=1;j<n;j++) {
			for(int k=0;k<=1;k++) {
				(f[i+1][j+1][k]+=f[i][j][k])%=mod;
				if(j>1||(j==1&&k==1))(f[i+1][j][k]+=f[i][j][k]*2%mod)%=mod;
				if(j>1||(j==1&&k==1)) (f[i+1][j-1][k]+=f[i][j][k])%=mod;
			}
		}
		//all black
		if(n>1)
		for(int k=0;k<=1;k++)
		(f[i+1][n][k]+=f[i][n][k])%=mod,(f[i+1][n-1][k]+=f[i][n][k])%=mod;
		
	}
	int ans=0;
	for(int i=0;i<=n;i++) {
		ans+=f[m][i][1];
//		cout<<f[m][i][1]<<" ";
		ans%=mod;
	}
	cout<<ans<<endl;
	return 0;
}

