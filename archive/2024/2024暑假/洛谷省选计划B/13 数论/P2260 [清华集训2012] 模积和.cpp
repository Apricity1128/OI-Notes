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
const int mod=19940417;
int _2,_6;
int pf(int n) {
	return (n*(n+1)%mod*(2*n+1)%mod)*_6%mod;
}
int calc(int n,int k) {
	int ans=0;
	for(int l=1,r;l<=n;l=r+1) {
		r=min((k/(k/l)),n);
		ans+=(r+l)%mod*(r-l+1)%mod*_2%mod*(k/l)%mod;
		ans%=mod;
	}
	return ans%mod;
}
int ksm(int a,int b) {
	if(b==1) return a%mod;
	int s=ksm(a,b/2);s=s*s%mod;
	if(b%2==1) s=s*a%mod;
	return s%mod;
}
void exgcd(int a,int b,int &x,int &y) {
	if(b==0) {
		x=1,y=0;
		return ;
	}
	exgcd(b,a%b,y,x);
	y-=a/b*x;
} 
signed main(){
//	fil();
	int x,y;
	exgcd(2,mod,x,y);_2=x;
	exgcd(6,mod,x,y);_6=x;
	while(_2<0) _2+=mod;
	while(_6<0) _6+=mod;
	int n=read(),m=read();
	int resm=(m%mod*m%mod-calc(m,m)%mod+mod)%mod;
	int resn=(n%mod*n%mod-calc(n,n)%mod+mod)%mod;
	int t=resm*resn%mod;
	if(n>m) swap(n,m);
	int t1=m*calc(n,n)%mod;
	int t2=n*calc(n,m)%mod;
	int ans=0;
	for(int l=1,r;l<=n;l=r+1) {
		r=min(n/(n/l),m/(m/l));
		ans+=(pf(r)-pf(l-1)+mod)%mod*(n/l)%mod*(m/l)%mod%mod;
		ans%=mod;
	}
	int sum=(n%mod*n%mod*m%mod-t1+mod-t2+ans+mod)%mod;	
	cout<<(t-sum+mod+mod)%mod<<endl;

	return 0;
}

