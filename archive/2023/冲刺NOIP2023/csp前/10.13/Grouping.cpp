#include <bits/stdc++.h>
#define int long long
const int DEBUG=1;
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
int n,m;
int aa[20][20],dp[1000000],val[1000000];
int calc(int c) {
	int res=0,cnt=0;
	vector<int>s;
	while(c) {
		cnt++;
		if(c%2==1) s.push_back(cnt);
		c=c/2;
	}
	for(int i=0;i<s.size();i++) {
		for(int j=0;j<i;j++) {
			res+=aa[s[i]][s[j]]; 
		}
	}
	return res;
}
signed main(){
	//fil();
	n=read();
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=n;j++) aa[i][j]=read();
	}
	int S=(1<<n),ans=-0x3f3f3f3f;
	for(int i=1;i<=S;i++) val[i]=calc(i);
	for(int i=1;i<=S;i++) {
		for(int j=i;j>=0;j=(j-1)&i) {
			dp[i]=max(dp[i],dp[j]+val[i-j]);
			ans=max(dp[i],ans);
//			cout<<dp[i]<<endl;
			if(j==0) break;
		}
	}
	cout<<ans;
	return 0;
}

