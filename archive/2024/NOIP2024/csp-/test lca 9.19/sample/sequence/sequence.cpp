#include <bits/stdc++.h>
#define ll long long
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
int w[N];
namespace sub1{
	void work() {
		for(int i=1;i<=n;i++) {
			for(int j=1;j<=n;j++) {
				for(int k=1;k<=n;k++) {
					for(int t=1;t<=n;t++) {
						if(j>=k&&j>=t) {
							f[i][j][k]=(f[i][j][k]+f[i-1][k][t]*w[j]%mod)%mod;
						}
					}
				}
			}
		}
	}
}
int main(){
//	fil();
	n=read();
	for(int i=1;i<=n;i++) {
		w[i]=read();
	}
	if(n<=500) sub1:work();
	return 0;
}

