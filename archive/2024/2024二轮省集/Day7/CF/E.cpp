#include <bits/stdc++.h>
#define ll long long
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
int ksm(int a,int b) {
	if(b==0) return 1;
	if(b==1) return a;
	int s=ksm(a,b/2)%mod;
	s=s*s%mod;
	if(b%2==1) s=s*a%mod;
	return ;
}
#define ls(x) (x<<1)
#define rs(x) (x<<1|1)
#define mid (l+r>>1)
int dp[N];
map<int,int>mp;
int build(int p,int l,int r) {
	if(mp[r-l+1]) return mp[r-l+1];
	if(l==r) {
		return p;
	}
	int len=r-l+1;
	int ans=0;
	ans+=build(ls(p),l,mid);
	ans%=mod;
	ans+=build(rs(p),mid+1,r);
	ans%=mod;
	ans+=p*(ksm(2,mid-l+1)-1);
	ans%=mod;
	ans+=p*(ksm(2,r-mid)-1);
	ans%=mod;
	return mp[r-l+1]=p;
}
void work() {
	int n=read();
		
}
int main() {
//	fil();
	int T=read();
	while(T--) {
		work();
	}
	return 0;
}

