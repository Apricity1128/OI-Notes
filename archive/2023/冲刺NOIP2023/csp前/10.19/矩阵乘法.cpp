#include <bits/stdc++.h>
#define ll long long
const int DEBUG=1;
#define debug if(DEBUG==1)
#define il inline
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
const int mod=1e9+7;	const int N=105;

int n;
struct M{
	int a[N][N];
	void init(){
		memset(a,0,sizeof a);
	} 
	M operator * (M b) const{
		M c;
		c.init();
		for(int i=1;i<=n;i++) {
			for(int j=1;j<=n;j++) {
				for(int k=1;k<=n;k++) {
					c.a[i][j]=(c.a[i][j]+a[i][k]*b.a[k][j])%mod;
				}
			}
		}
		return c;
	}
}; 
M ksm(M a,int k){
	if(k==1) return a;
	M s=ksm(a,k/2);
	s=s*s;
	if(k&1) s=s*a;
	return s;
}
signed main(){
	M a;
	a.init();
	n=read();
	int k=read();
	for(int i=1;i<=n;i++) a.a[i][i]=1;
	if(k==0) {
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=n;j++) {
			printf("%lld ",a.a[i][j]);
		}
		printf("\n");
	}
	return 0;	
	}
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=n;j++) a.a[i][j]=read();
	}
	M b=ksm(a,k);
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=n;j++) {
			printf("%lld ",b.a[i][j]);
		}
		printf("\n");
	}
	
	return 0;
}

