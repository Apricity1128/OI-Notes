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
const int N=20,mod=1e9+7;
int a[N][N];
int gauss() {
	int tag=0;
	for(int i=2;i<=n+1;i++) {
		for(int j=i+1;j<=n+1;j++) {
			while(a[i][i]) {
				int q=a[j][i]/a[i][i];
				for(int k=i;k<=n+1;k++) a[j][k]=(a[j][k]-a[i][k]*q%mod+mod)%mod;
				swap(a[i],a[j]);tag^=1;
			} 
			swap(a[i],a[j]);tag^=1;
		}
	}
	int ans=1;
	for(int i=2;i<=n+1;i++) ans=ans*a[i][i]%mod;
	if(tag==1) return (mod-ans%mod+mod)%mod;
	else return ans%mod;
}
int D[N][N],E[N][N];
vector<pii>s[N];
int Matrix_Tree(int S) {
	memset(a,0,sizeof a);
	for(int i=1;i<=n;i++) {
		if(!(S&(1<<i-1))) continue;
		for(pii x:s[i]) {
			int u=x.fi,v=x.se,w=1;
			D[u][u]+=w,D[v][v]+=w,E[u][v]+=w,E[v][u]+=w;
		}
	} 
	for(int i=1;i<=n+1;i++) {
		for(int j=1;j<=n+1;j++) {
			a[i][j]=(D[i][j]-E[i][j]+mod)%mod;
			D[i][j]=E[i][j]=0;
		}
	}
	return gauss(); 
}
#define sgn(x) (((x)%2==0?1:(mod-1)))
signed main() {
//	fil();
	n=read();
	for(int i=1;i<n;i++) {
		int k=read();
		for(int j=1;j<=k;j++) {
			int u=read(),v=read();
			s[i].push_back(pii(u,v));
		}
	}
	n--;
	int ans=0;
	for(int i=0;i<(1<<n);i++) {
//		cout<<i<<" "<<Matrix_Tree(i)<<endl;
		ans+=sgn(n-__builtin_popcount(i))*Matrix_Tree(i)%mod;
		ans%=mod;
//		cout<<ans<<endl;; 
	}
	cout<<ans<<endl;
	
	return 0;
}

