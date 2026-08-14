#include <bits/stdc++.h>
#define int long long
#define db if(0)
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("data.in","r",stdin);
//	freopen("data.out","w",stdout);
}  
const int N=4e6+150;
int dp[N],t[N],s[N];
signed main(){
	int n=read(),m=read(),ed=0;
	for(int i=1;i<=n;i++) {
		int x=read();
		t[x]+=x;ed=max(ed,x);
	}
	for(int i=1;i<=ed;i++) s[i]=s[i-1]+t[i];
	memset(dp,0x3f,sizeof dp);
	dp[0]=0;
	for(int i=1;i<=ed;i++) {
		for(int j=max(0ll,i-2*m+1);j<=max(-1ll,i-m);j++) {
			dp[i]=min(dp[i],dp[j]+t[i]*(i-j)-(s[i]-s[j+1]));
		}
		cout<<dp[i]<<endl;
	}
	cout<<dp[ed]<<endl;
	return 0; 
}
