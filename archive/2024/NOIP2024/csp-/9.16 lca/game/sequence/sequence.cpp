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
const int N=4e3+500;
int f[N][N];
int main(){
//	fil();
	n=read();
	for(int i=1;i<=n;i++) a[i]=read();
	for(int j=1;j<=n;j++) f[0][j]=1;
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=n;j++) {
			for(int k=1;k<=n;k++) {
				f[i+1][max(j,k)]+=f[i][j]*a[max(j,k)]%mod;
				f[i+1][max(j,k)]%=mod;
			}
		}
		
	}
	return 0;
}

