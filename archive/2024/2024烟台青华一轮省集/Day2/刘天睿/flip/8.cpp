#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
inline int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("ex_flip3.in","r",stdin);
//	freopen("flip.out","w",stdout);
}
const int N=5e4+5;
int a[N],dp[N],n,ans[N];
int calc(int x) {
	int res=0;
	for(int i=1;i<=tot;i++) {
		if(vec.fi>=x) {
			res-=vec.se;sum++;
		}else{
			res+=vec.se; 
		}
	}
	ans[x]=max(dp[x-sum]+res,ans[x]);
	return dp[x-sum]+res;
}
int check(int mid) {
	return calc(mid)-calc(mid-1);
}
bool cmp(pii a,pii b) {
	return a.fi<b.fi;
}
void cg() {
	//O(n log)重构 
	sort(vec+1,vec+1+n,cmp); 
	for(int i=1;i<=n;i++) {
		if(vec[i].fi<=)	 
	}
	for(int i=1;i<=tot;i++) {
		int x=vec[i].fi,y=vec[i].se;
		for(int j=n;j>=x;j--) dp[j]=dp[j-1]-y; 
		for(int j=1;j<=n;j++) 
	}
	return ;
}
signed main() {
	fil();
	n=read();
	int B=500;
//	n=5000;
	for(int i=1;i<=n;i++) a[i]=read();
//	ans[0]=0;	
	for(int i=1;i<=n;i++) {
		if(tot>=B) {
			cg();
		}
		int l=1,r=n,res=0,mid;
		while(l<=r) {
			mid=(l+r)>>1;
			//O(n\sqrt(\log))
			if(check(mid)<-2*a[i]) {   
			} 
		}
		
		vec[++tot]=pii(res,a[i]);
		for(int j=n;j>=1;j--) {
			dp[j]=max(dp[j-1]-a[i],dp[j]+a[i]);
			ans[j]=max(ans[j],dp[j]);
		} 	
		dp[0]=dp[0]+a[i];
		ans[0]=max(ans[0],dp[0]);
	}
	for(int i=0;i<=n;i++) cout<<ans[i]<<" ";
	return 0;
}
