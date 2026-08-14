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
	freopen("reserve8.in","r",stdin);
	freopen("reserve.out","w",stdout);
}
const int N=5e5+500;
int a[N],b[N],c[N],sc[N],sb[N];
int calc(int l,int r){
	if(r<l) return 0;
	return sb[r]-sb[l-1];
}
vector<int>s[N];
int dp[N];
int st[N][20],n,p[N];
void init(){
	for(int i=1;i<=n;i++) st[i][0]=dp[i];
	int x=log2(n);
	for(int i=1;i<=x;i++) {
		for(int j=1;j+(1<<i)-1<=n;j++) {
			st[j][i]=min(st[j][i-1],st[j+(1<<(i-1))][i-1]);
		}
	}
}
int query(int l,int r){
	if(l>r) return (1e18);
	int len=(r-l+1);
	int x=log2(len);
	return min(st[l][x],st[r-(1<<x)+1][x]);	
}
int hz[N];
signed main(){
//	fil();
	n=read();
	for(int i=1;i<=n;i++) a[i]=read();
	for(int i=1;i<=n;i++) b[i]=read(),sb[i]=sb[i-1]+b[i];
	for(int i=1;i<=n;i++) c[i]=read(),sc[i]=sc[i-1]+c[i];
	dp[n]=a[n],hz[n]=b[n];
	for(int i=n-1;i>=1;i--) {
		dp[i]=dp[i+1]-a[i+1]+a[i]+b[i+1];
		hz[i]=hz[i+1]+b[i];
	}
	init();
//	for(int i=1;i<=n;i++) cout<<dp[i]<<" ";
//	cout<<endl;
//	return 0;
	int q=read();
while(q--) {
	int m=read(),res=0,las=0;
	for(int i=1;i<=m;i++) {
		int x=read();
		p[i]=x;
		res+=calc(las+1,x-1);
		las=x;
	}
	res+=calc(las+1,n);
//	cout<<res<<endl;
	int ans=res,pre=0,qz=0;
	for(int i=1;i<=m;i++) {
		if(pre+1<=p[i]-1)
		res-=calc(pre+1,p[i]-1);
		if(pre+1<=p[i]-1){
			int t=query(pre+1,p[i]-1)-hz[p[i]];	
			ans=min(ans,qz+t+res);                                    
		}
		//point
		qz+=c[p[i]];
		ans=min(ans,qz+a[p[i]]+res);
		pre=p[i];
	}
	//seg
	int t=query(pre+1,n);
	ans=min(ans,qz+t);
	printf("%lld\n",ans);
	
}
	return 0;
}

