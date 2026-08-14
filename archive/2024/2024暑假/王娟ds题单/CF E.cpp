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
const int N=500+50;
int f[N][N],g[N][N];
void work() {
	int n=read(),m=read(),mod=read();
	for(int i=1;i<=n;i++) for(int j=1;j<=m;j++) f[i][j]=g[i][j]=0;
	for(int i=n;i>=1;i--) {
		for(int j=0;j<=m;j++) {
			if(i==n) f[i][j]=g[i][j]=1;
			else {
				for(int k=0;k<=j;k++) {
					for(int t=0;t<=j-k;t++) {
						if(t<(j-k-t)) f[i][j]+=g[i+1][t]*f[i+1][(j-k-t)];
						else if(t>(j-k-t)) f[i][j]+=f[i+1][t]*g[i+1][j-k-t];
						g[i][j]+=g[i+1][t]*g[i+1][j-k-t];
					}
				}
			}
			cout<<f[i][j]<<" ";
		}
		cout<<endl;
	}
	cout<<f[1][m]*(1<<n-1)<<endl;
}
int main(){
//	fil();
	int T=read();while(T--) work();
	return 0;
}

