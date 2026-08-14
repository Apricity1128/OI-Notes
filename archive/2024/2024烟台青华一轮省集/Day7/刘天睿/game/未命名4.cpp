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
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
int C(int x) {
	return x*(x-1)/2;
}
const int N=2e5+500;
int c[N],ans[N],cf[N];
void work() {
	int n=read(),b=read(),x=read(),maxx=0;
	int res=0;
	for(int i=1;i<=n;i++) c[i]=ans[i]=0;
	for(int i=1;i<=n;i++) {
		c[i]=read();maxx=max(maxx,c[i]);
		int xxx;
		for(int k=1;k<=c[i]+1;k++) {
			xxx=(C(c[i]/k)*(k-c[i]%k)+C((c[i]+k-1)/k)*(c[i]%k)-C(c[i]))*b; 
			cf[k]-=xxx,cf[k+1]+=xxx;
			ans[k]-=xxx;
		}
		cf[c[i]+2]-=xxx;
	}
	int t=0;
	for(int i=1;i<=maxx;i++) {
//		cout<<
		t=t+cf[i];
		res=max(res,t-(i-1)*x);
	}
	for(int i=1;i<=maxx;i++) cf[i]=0;
	cout<<res<<endl;
}
signed main() {
//	fil();
	int T=read();
	while(T--) work();
	return 0;
}
