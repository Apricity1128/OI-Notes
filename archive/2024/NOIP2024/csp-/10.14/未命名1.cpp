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
const int N=5e5+5;
int a[N],b[N],dp[N],n,m;
bool check(int x) {
	for(int i=0;i<n;i++) {
		if(a[i]>=x) b[i]=1;
		else b[i]=-1;
		dp[i]=-1e9;
	}
	dp[0]=b[0];
	for(int i=1;i<n;i++) {
		if(i%m==0) {
			dp[i]=max(dp[i-m],b[i]);
		} else{
			dp[i]=max(dp[i-1]+b[i],dp[i]);
			if(i>m) dp[i]=max(dp[i-m],dp[i]);
		} 
	
	}
	return dp[n-1]>0;
}
void work() {
	n=read(),m=read();
	int mx=0;
	for(int i=0;i<n;i++) a[i]=read(),mx=max(mx,a[i]);
	int l=1,r=mx;
	while(l<=r) {
		int mid=(l+r)/2;
		if(check(mid)) {
			l=mid+1;
		}else{
			r=mid-1;
		}
	} 
	cout<<r<<"\n";
}
int main(){
	//fil();
	int T=read();while(T--) work();
	return 0;
}

