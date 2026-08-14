#include <bits/stdc++.h>
#define int long long
const long long MD=1e9+7;
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("permutation.in","r",stdin);
	freopen("permutation.out","w",stdout);
}
const int SN=1e7+100;
bool p[SN];
int prime[SN];
int cnt;
signed main(){
	fil();
	int sn=1e7+10; 
	p[1]=1;
	for(int i=2;i<=sn;i++) {
		if(!p[i]) prime[++cnt]=i;
		for(int j=1;j<=cnt&&i*prime[j]<=sn;j++) {
			p[i*prime[j]]=1;
			if(i%prime[j]==0) {
				break;
			}
		}
	}
	int t=read();
while(t--) {
	int a=read(),b=read(),c=read(),d=read();
	long long ans=1;
	for(int i=1;i<=cnt&&prime[i]<=max(b,d);i++) {
		int x=prime[i],res1=0,res2=0;
		while(x<=max(b,d)) {
			res1+=((b/x)-(a-1)/x),res2+=((d/x)-(c-1)/x);
			x=x*prime[i];
		}
		int k=min(res1,res2);
		if(k){
			for(int j=1;j<=k;j++) ans=ans*prime[i]%MD;
		}
//		if(res1>res2) {
//			flag=1;puts("NO");
//			break;
//		}
	}
	printf("%lld\n",ans);
}
	return 0;
}

