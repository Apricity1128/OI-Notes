#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi firest
#define se second
using namespace std;
void fil() {
	freopen("number.in","r",stdin);
	freopen("number.out","w",stdout);
} 
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
int n,mod;
const int N=1e4+5;
int dp[N][11][4][2];
int work(int len,int num,int cnt,int lim) {
//	cout<<len<<" "<<num<<" "<<cnt<<" "<<endl;
	if(len==0) return 1;
	if(len>n) return 0;
	if(dp[len][num][cnt][lim]) return dp[len][num][cnt][lim];
	int ans=0;
	if(lim!=0) {
		if(cnt==0) {
			ans+=work(len-3,num,cnt,lim)*10%mod;
			ans%=mod;
			for(int i=1;i<=len/3&&len-1-i*3>=0;i++) for(int j=1;j<=9;j++) ans+=work(len-1-i*3,j,2,1)*work(i*3,0,0,0)%mod,ans%=mod;
			for(int i=1;i<=len/3&&len-2-i*3>=0;i++) for(int j=0;j<=9;j++) ans+=work(len-2-i*3,j,1,1)*work(i*3,0,0,0)%mod,ans%=mod;
			return dp[len][num][cnt][lim]=ans;
		}
		if(cnt==1) {
			if(len<=1) return 1;
			return dp[len][num][cnt][lim]=work(len-1,0,0,1);
		}
		if(cnt==2) {
			if(len<=2) return 1;
			ans=work(len-2,0,0,1);
			for(int i=1;i<=len/3&&len-1-i*3>=0;i++) ans+=work(len-1-i*3,num,1,0)*work(i*3,0,0,0)%mod,ans%=mod;
			return dp[len][num][cnt][lim]=ans;
		}
	}  
	if(cnt==0) {
		ans+=work(len-3,num,cnt,lim)*10%mod;
		ans%=mod;
		for(int i=1;i<=len/3&&len-1-i*3>=0;i++) for(int j=0;j<=9;j++) ans+=work(len-1-i*3,j,2,0)*work(i*3,0,0,0)%mod,ans%=mod;
		for(int i=1;i<=len/3&&len-2-i*3>=0;i++) for(int j=0;j<=9;j++) ans+=work(len-2-i*3,j,1,0)*work(i*3,0,0,0)%mod,ans%=mod;
		return dp[len][num][cnt][lim]=ans;
	}
	if(cnt==1) {
		if(len<=1) return 1;
		return dp[len][num][cnt][lim]=work(len-1,0,0,0);
	}
	if(cnt==2) {
		if(len<=2) return 1;
		ans=work(len-2,0,0,0);
		for(int i=1;i<=len/3&&len-1-i*3>=0;i++) ans+=work(len-1-i*3,num,1,0)*work(i*3,0,0,0)%mod,ans%=mod;
		return dp[len][num][cnt][lim]=ans;
	}
}
signed main() {
//	fil();
	n=read(),mod=read();
	int ans=0;
	for(int i=1;i<=n/3;i++) {
		ans+=work(i*3,0,0,0);
		ans%=mod;
	}
	cout<<ans;
	return 0;
}
