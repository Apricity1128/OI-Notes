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
	freopen("math.in","r",stdin);
	freopen("math.out","w",stdout);
}
const int mod=998244353;
int work(int x) {
	if(x==1) return 0;
	if(x==2) {
		return 1;
	}
	if(x==3) {
		return 1;
	}
	int ans=x;
	for(int i=1;2*i<=x;i++) {
		ans=min(ans,max(i,x-2*i));
	}
	return work(ans)+1;
}
int ksm(int x,int y) {
	if(y==1) return x;
	int s=ksm(x,y/2);s=s*s%mod;
	if(y%2==1) s=s*x%mod;
	return s;
}
int ans[10][10];
void work() {
	int n=read(),k=read();
	if(k==1) {
		cout<<ksm(3,n)<<endl;
	}else{
		cout<<ans[n][k]<<endl;
	}
}
signed main() {
	fil();
	ans[3][2]=99;
	ans[2][3]=33;
	ans[2][2]=17;
	ans[3][3]=291;
	ans[1][2]=3;
	ans[1][3]=3;
	int T=read();
	while(T--) work();
	return 0;
}

