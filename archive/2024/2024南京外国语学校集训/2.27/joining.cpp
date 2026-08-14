#include <bits/stdc++.h>
#define ll long long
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
	freopen("joining.in","r",stdin);
	freopen("joining.out","w",stdout);
}
const int N=350;
int dp[N][N];
#define pii pair<int,int>
#define fi first
#define se second
pii a[N];
const int mod=998244353;
int ksm(int a,int b) {
	if(b==1) return a%mod;
	int s=ksm(a,b/2)%mod;s=s*s%mod;
	if(b%2==1) s=s*a%mod;
	return s;
}
bool cmp(pii a,pii b) {
	return a.fi<b.fi;
}
vector<int>v[N];
int main(){
	//fil();
	int n=read();
	int cnt=0;
	for(int i=1;i<=n;i++) {
		int m=read();
		for(int j=1;j<=m;j++) {
			int x=read();
			v[i].push_back(x);
			a[++cnt]={x,i};
		}
		sort(v[i].begin(),v[i].end());
	}
	sort(a+1,a+1+cnt,cmp);
	int ans=0;
	for(int i=1;i<=cnt;i++) {
		memset(dp,0,sizeof dp);
		dp[0][0]=1;
		for(int j=1;j<=n;j++) {
			for(int k=0;k<=n;k++) {
				if(j==a[i].se) continue;
				int pos=lower_bound(v[j].begin(),v[j].end(),a[i].fi)-v[j].begin();
				if(j==a[i].se+1) {
					if(j>=2) (dp[j][k]=dp[j-2][k]*(v[j].size()-pos)%mod+dp[j-2][k-1]*pos%mod)%=mod;
				}else{
					(dp[j][k]=dp[j-1][k]*(v[j].size()-pos)%mod+dp[j-1][k-1]*pos%mod)%=mod;
				}
				if(j==n) {
					ans=ans+a[i].fi*dp[j][k]%mod*ksm(10,k)%mod;
					ans%=mod;
				}
			}
		}
	}
	cout< <ans<<endl;
	return 0;
}

