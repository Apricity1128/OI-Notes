#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("array.in","r",stdin);
	freopen("array.out","w",stdout);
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
//	for(int i=1;i<=100;i++) cout<<prime[i]<<endl;
	int t=read();
while(t--) {
	int a=read(),b=read(),c=read(),d=read(),flag=0;
	for(int i=1;i<=cnt&&prime[i]<=max(b,d);i++) {
		int x=prime[i],res1=0,res2=0;
		while(x<=max(b,d)) {
			res1+=((b/x)-(a-1)/x),res2+=((d/x)-(c-1)/x);
			x=x*prime[i];
		}
//		cout<<res1<<" "<<res2<<endl;
		if(res1>res2) {
			flag=1;puts("NE");
			break;
		}
	}
	if(!flag) puts("DA");
}
	return 0;
}

