#include <bits/stdc++.h>
#define int long long
const int DEBUG=1,mod=998244353;
#define debug if(DEBUG==1)
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("array.in","r",stdin);
	freopen("array.out","w",stdout);
}
const int N=3e5+5,SN=1e3+5;
int dp[N],a[N],t[SN][SN];
signed main(){
	int n=read();
	for(int i=1;i<=n;i++) a[i]=read();
	dp[1]=1;
	int sum=0;
	int B=sqrt(n+1);
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=B;j++) {
			dp[i]+=t[i%j][j];	
			dp[i]%=mod;		
		}
		if(a[i]>=B) {
			for(int j=1;j<=n&&i+j*a[i]<=n;j++) {
				dp[i+j*a[i]]=(dp[i+j*a[i]]+dp[i])%mod;
			}
		}
		else{
			t[i%a[i]][a[i]]+=dp[i];
			t[i%a[i]][a[i]]%=mod;
		}
		sum+=dp[i];
		sum%=mod;
	}
	cout<<sum;
	//fil();
	return 0;
}

