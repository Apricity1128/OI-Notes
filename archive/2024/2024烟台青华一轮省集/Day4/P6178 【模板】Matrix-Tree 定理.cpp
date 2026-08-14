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
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
int n,m,t;
const int N=510;
int mod;
int a[N][N];
int gauss() {
	int tag=0;
	for(int i=1;i<=n;i++) {
		for(int j=i+1;j<=n;j++) {
			while(a[i][i]) {
				int q=a[j][i]/a[i][i];
				for(int k=i;k<=n;k++) a[j][k]=(a[j][k]-a[i][k]*q%mod+mod)%mod;
				swap(a[i],a[j]);tag^=1;
			} 
			swap(a[i],a[j]);tag^=1;
		}
	}
	int ans=1;
	for(int i=1;i<=n;i++) ans=ans*a[i][i]%mod;
	if(tag==1) return (mod-ans%mod+mod)%mod;
	else return ans%mod;
}
int D[N][N],E[N][N];
signed main() {
//	fil();
	n=read(),m=read(),mod=read();t=1;
	for(int i=1;i<=m;i++) {
		int u=read(),v=read(),w=1;//,w=read();
		if(t==0) D[u][u]+=w,D[v][v]+=w,E[u][v]+=w,E[v][u]+=w;
		else D[u][u]+=w,E[u][v]+=w;
	} 
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=n;j++) {
			a[i][j]=(D[i][j]+E[i][j]+mod)%mod;
		}
	}
	cout<<gauss()<<endl;
	return 0;
}

