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
const int N=1e7+500,M=1e5+5,mod=(1<<30);
int s[N],a[N],n,g[N];
int pow(int a) {
	return a*a;
}
int b[N],p[M],l[M],r[M];
void xorshift() {
	int x=read(),y=read(),z=read();
	b[1]=read(),b[2]=read();
	int m=read();
	for(int i=1;i<=m;i++) p[i]=read(),l[i]=read(),r[i]=read();
	for(int i=3;i<=n;i++) b[i]=(x*b[i-1]+y*b[i-2]+z)%mod;
	for(int j=1;j<=m;j++) {
		for(int i=p[j-1]+1;i<=p[j];i++) {
			a[i]=(b[i]%(r[j]-l[j]+1))+l[j];
		}
	}
}
namespace sub1{
	
}
int calc(int x) {
	return 2*s[x]-s[g[x]];
}
int head=1,tail=0,q[N];
signed main(){
//	fil();
	n=read();
	int typ=read();
	for(int i=1;i<=n;i++) a[i]=read(),s[i]=s[i-1]+a[i];
//	memset(dp,0x3f,sizeof dp);
//	dp[0][0]=0;
	int ans=5e18;
//	sub1::work();
//	for(int i=1;i<=n;i++) {
//		for(int j=0;j<=i;j++) {
//			for(int k=0;k<=j;k++) {
//				if(s[j]-s[k]<=s[i]-s[j]) {
//					dp[i][j]=min(dp[i][j],dp[j][k]+pow(s[i]-s[j]));
//				} 
//			}
//			
//			if(i==n) ans=min(ans,dp[i][j]);
//		}
//	}
//	for(int i=1;i<=n;i++) {
//		for(int j=0;j<=i;j++) {
//			if(dp[i][j]>1e18) cout<<"-1 ";
//			else cout<<dp[i][j]<<" ";
//		}
//		cout<<endl;
//	}
//  sub2::work():
	q[++tail]=0;
	for(int i=1;i<=n;i++) {
		while(head+1<=tail&&calc(q[head+1])<=s[i]) head++;
		if(head<=tail) g[i]=q[head];
		else g[i]=i-1;
		int tmp=g[i];
		while(head<=tail&&calc(q[tail])>calc(i)) tail--;
		q[++tail]=i;
		for(int j=i;j>=0;j--) {
			if(s[i]-s[j]>=s[j]-s[g[j]]) {
				g[i]=j;break;
				
			}
		}
//		cout<<i<<" "<<tmp<<" "<<g[i]<<"\n";
//		for(int j=head;j<=tail;j++) cout<<q[j]<<" ";
//		cout<<endl;
		assert(tmp==g[i]);
	}
	ans=0;
	for(int i=n;i>=1;i=g[i]) {
		ans+=pow(s[i]-s[g[i]]);
	}
	
	cout<<ans<<endl;
	return 0;
}
