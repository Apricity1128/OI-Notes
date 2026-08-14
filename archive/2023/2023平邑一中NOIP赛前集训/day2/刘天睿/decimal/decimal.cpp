#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	int h=0,tag=1;char c=getchar();
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("decimal.in","r",stdin);
	freopen("decimal.out","w",stdout);
}
const int m1=998244353;
int ksm(int a,int k,int mod) {
	if(k==1) return a;
	int s=ksm(a,k/2,mod)%mod;
	s=s*s%mod;
	if(k&1) s=s*a%mod;
	return s%mod;
}
const int m2=1e9+7;
signed main(){
	int n=6;
	int x=ksm(n,m1-2,m1),y=ksm(n,m2-2,m2);
//	cout<<x%mod<<endl;
	for(int p=1;p<=n*n;p++) {
		int a=x*(ksm(10,p,m1)-1)%m1,b=y*(ksm(10,p,m2)-1)%m2;
//		cout<<a<<" "<<b<<"\n";
		if(a==b) {
			cout<<p<<endl;
		}
	}
	for(int i=0;i<=sqrt(p);i++) {
	 	int k=ksm(a,i)%p;
	 	f[k]=i;
	}
	int q=sqrt(p);
	for(int i=0;i<=q;i++) {
		int mi=ksm(a,i*q)%p;
		int ny=ksm(mi,p-2)%p;
		int t=b*ny%p;
		if(f.find(t)!=f.end()) {
		int x=f[t]+i*q;
		cout<<x<<endl;
		return 0;
		}
	}
	return 0;
}

