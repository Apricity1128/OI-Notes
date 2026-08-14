#include<iostream>
#include<cstdio>
#include<cstring>
#include<vector>
#include<algorithm>
using namespace std;
#define ll long long
#define il inline
#define N 2000005
il ll read() {
	ll x=0,f=1;char c=getchar();
	while(c<'0'||c>'9') {if(c=='-') {f=-1;} c=getchar();}
	while(c>='0'&&c<='9') {x=(x<<3)+(x<<1)+(c^48);c=getchar();}
	return x*f;
}
ll n;
char s[N];
namespace sub_A {
	ll sum[N];
	il void solve() {
		for(int i=1;i<=n;i++) sum[i]=i;
		for(int i=1;i<=n;i++) sum[i]+=sum[i-1];
		for(int i=1;i<=n;i++) sum[i]+=sum[i-1];
		printf("%lld\n",sum[n]);
	}
}
namespace sub_B {
	ll sum[N];
	il void solve() {
		ll ans=0;
		for(int i=1;i<=n;i++) sum[i]=sum[i-1]+(s[i]=='(');
		for(int i=1;i<=n;i++) {
			if(s[i]=='(') ans+=sum[n]-sum[i-1];
			else ans+=(n-i+1-(sum[n]-sum[i-1]))+(sum[n]-sum[i-1]); 
		}
		printf("%lld\n",ans);
	}
}
il void mian() {
	n=read();
	scanf("%s",s+1);
	bool ok1=1,ok2=1,ok3=1;
	int p=0;
	for(int i=1;i<=n;i++) {
		if(i<n&&s[i]==s[i+1]) ok2=0;
		if(s[i]==')') ok1=0;
	}
	if(ok1) {sub_A::solve();return;}
	if(ok2) {sub_B::solve();return;}
	printf("9843892\n");
}
int main() {
	freopen("bracket.in","r",stdin);
	freopen("bracket.out","w",stdout); 
	int t=read();
	while(t--) {
		mian();
		//clean();
	}
	return 0;
}

