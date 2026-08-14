#include <bits/stdc++.h>
#define int long long
#define db if(0)
#define il inline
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
map<int,int>mp;
int p;
int ksm(int a,int b) {
	if(b==1) return a%p;
	int s=ksm(a,b/2);
	s=s*s%p;
	if(b%2) s=s*a%p;
	return s;
}
int calc(int y,int z) {
	y%=p;
	z%=p;
	mp.clear();
	int B=sqrt(p);
	int t0=ksm(y,B),t=t0;
	mp[1]=0;
	for(int i=1;i<=sqrt(p);i++) {
		mp[t]=i;
		t=t*t0%p;
	}
	int y0=y;y=1;
	for(int i=0;i<=B;i++) {
		int k=z*ksm(y,p-2)%p;
		if(mp.find(k)!=mp.end()) {
			return mp[k]*B+i;
		}
		y=y*y0%p;
	}
	return -1;
}
signed main(){
	//fil();
	int T=read(),k=read();
	for(int i=1;i<=T;i++) {
		int u=read(),v=read();
		p=read();
		if(k==1) printf("%lld\n",ksm(u,v)%p);
		if(k==2) {
			v%=p;
			if(u%p==0) {
				puts("Orz, I cannot find x!");
				continue;
			}
			if(v==0) {
				puts("0");continue;
			}
			if(__gcd(v,p)!=1) puts("Orz, I cannot find x!");
			else printf("%lld\n",v*ksm(u,p-2)%p);
		} 
		if(k==3) {
			int t=calc(u,v);
			if(t==-1) puts("Orz, I cannot find x!");
			else printf("%lld\n",t);
		} 
	}
	return 0;
}

