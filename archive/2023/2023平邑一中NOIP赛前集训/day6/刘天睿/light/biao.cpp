#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	int h=0,tag=1;char c=getchar();
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
//	freopen("light.in","r",stdin);
//	freopen("biao.out","w",stdout);
}
const int N=6e7+100;
bool p[N];
int prime[N];
int main(){
	fil();
	printf("int biao[10000]={0,");
	int n=read();
	p[0]=p[1]=1;
	int cnt=0;	
	for(int i=2;i<=n;i++) {
		if(!p[i]) prime[++cnt]=i;
		for(int j=1;j<=cnt&&prime[j]*i<=n;j++) {
			p[prime[j]*i]=1;
			if(i%prime[j]==0) break;
		} 
	}
	int ans=0;
	for(int i=2;i<=n;i++) {
		if(!p[i]) {
			ans++;continue;
		}
		int x=i,k=0;
		for(int j=1;j<=cnt&&prime[j]*prime[j]<=x;j++) {
			if(x%prime[j]==0) k++;
			while(x%prime[j]==0) x/=prime[j];
			if(x==1) break;
		}
		if(x!=1) k++;
		if(k%2==1) ans++;
//		if((i%int(5e5))==0) printf("%d,",ans);
	}
	cout<<ans;
	return 0;
}
//12345678:6174105
//24998848
