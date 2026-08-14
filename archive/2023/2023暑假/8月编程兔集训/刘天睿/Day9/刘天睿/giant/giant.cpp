#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N=3005;
int f[N][N];
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h; 
}
vector<int>s[N];
const int mod=1e9+7;
signed main(){
	freopen("giant.in","r",stdin);
	freopen("giant.out","w",stdout);
	int n=read(),m=read(),ans=0;
	f[0][1]=1;
	for(int i=1;i<=n;i++) {
		for(int j=1;j*j<=i;j++) {
			if(i%j==0) {
				s[i].push_back(j);
				if(j*j!=i)s[i].push_back(i/j);
			}
		}
	}
	for(int i=1;i<=m;i++) {
		for(int j=1;j<=n;j++) {
			for(int k=0;k<s[j].size();k++) {
					f[i][j]=(f[i][j]+f[i-1][s[j][k]])%mod;
			}
			ans=(ans+f[i][j])%mod;
		}
	}
	cout<<ans;	
	return 0;
}
