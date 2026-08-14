#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
inline int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("atom.in","r",stdin);
	freopen("atom.out","w",stdout);
}
const int N=9,mod=1e9+7;
int a[N][N];
int n;
int id(int x,int y) {
	return (x-1)*n+y;
}
int b[N][N],inv[N][N];
int ksm(int x,int y) {
	if(y==1) return x%mod;
	if(y==2) return x*x%mod;
	int s=ksm(x,y/2);s=s*s%mod;
	if(y%2==1) s=s*x%mod;
	return s%mod; 
}int p[N];
pii v[N*N];
int cnt,ctt,ct;
int calc(int s) {
	int ans=1;
	for(int i=1;i<=cnt;i++) {
		int x=v[i].fi,y=v[i].se;
		if((1<<(i-1))&s) ans=ans*inv[x][y]%mod,b[x][y]=1,ctt++;
		else ans=ans*(1-inv[x][y]+mod)%mod;
	}
	return ans%mod;
}
void work1() {
	int m=n*n;
	int res=0;
	for(int i=0;i<(1<<cnt);i++) {
		for(int j=1;j<=n;j++) p[j]=j;
		for(int j=1;j<=cnt;j++) b[v[j].fi][v[j].se]=0;
		int t=calc(i);
		if(ctt+ct<=n) continue;
		do{
			int ans=1;for(int k=1;k<=n;k++) ans*=b[k][p[k]];
			if(ans==1) {
				res=(res+t)%mod;
				break;
			}
			ans=1;
			for(int k=1;k<=n;k++) ans*=b[p[k]][k];
			if(ans==1) {
				res=(res+t)%mod;
				break;
			}	
		}while(next_permutation(p+1,p+1+n));
	
	}
	cout<<res<<endl;
}
signed main() {
	fil();
	n=read();
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=n;j++) {
			a[i][j]=read();inv[i][j]=a[i][j]*ksm(100,mod-2)%mod;
			if(a[i][j]==0) b[i][j]=0;
			else if(a[i][j]==100) b[i][j]=1,ct++; 
			else v[++cnt]=pii(i,j);
		}
	}
	if(n<=7) work1();
	return 0;
}

