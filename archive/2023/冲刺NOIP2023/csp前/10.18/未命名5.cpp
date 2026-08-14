#include <bits/stdc++.h>
const int INF=0x3f3f3f3f;
using namespace std;
int read() {
	char c=getchar();
	int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
const int N=210;
int a[N],b[N];
int n,k;
struct edge {
	int v,nxt,w;
} e[N*4];
int tot;
int h[N];
int ans=INF;
void add(int u,int v,int w) {
	e[++tot].v=v;
	e[tot].w=w;
	e[tot].nxt=h[u];
}
namespace sub1 {
	const int M=4e2+5;
	int a[M],b[M],sa[M],sb[M],pa[M],pb[M];
	int c[M];
	int d[M][M],f[M][M];
	void dfs(int x,int cur) {
		if(x==k) {
			memcpy(f,d,sizeof(f));
			for(int i=1; i<=k; i++) {
				f[c[i]][c[i]+n+1]=0;
				f[c[i]+n+1][c[i]]=0;
			}
			for(int k=0; k<=2*n+1; k++) {
				for(int i=0; i<=2*n+1; i++) {
					for(int j=0; j<=2*n+1; j++) {
						f[i][j]=min(f[i][j],f[i][k]+f[k][j]);
					}
				}
			}
			int t=0;
			for(int i=0; i<=n*2+1; i++) {
				for(int j=0; j<=n*2+1; j++) {
					t=max(t,f[i][j]);
				}
			}
			ans=min(ans,t);
		}
		for(int i=cur+1; i<=n; i++) {
			c[x+1]=i;
			dfs(x+1,i);
		}
	}
	void solve() {
		for(int i=0; i<n; i++) cin>>a[i];
		for(int i=0; i<n; i++) cin>>b[i];
		sa[0]=a[0];
		sb[0]=b[0];
		for(int i=1; i<n; i++) {
			sa[i]=sa[i-1]+a[i];
			sb[i]=sb[i-1]+b[i];
		}
		memset(d,0x3f,sizeof(d));
		for(int i=0; i<n; i++) {
			d[i][i+1]=a[i];
			d[i+1][i]=a[i];
			d[i+n+1][i+n+2]=b[i];
			d[i+n+2][i+n+1]=b[i];
		}
		for(int i=n-1; ~i; i--) {
			pa[i]=pa[i+1]+a[i];
			pb[i]=pb[i+1]+b[i];
		}
		dfs(0,-1);
		cout<<ans<<"\n";
		exit(0);
	}
}
void file() {
	freopen("diameter.in","r",st
	din);
	freopen("diameter.out","w",stdout);
}
signed main() {
	file();
	n=read();
	k=read();
	if(n<=10) {
		sub1::solve();
		return 0;
	}
	for(int i=1; i<=n; i++) {
		a[i]=read();
		add(i-1,i,a[i]);
		add(i,i-1,a[i]);00000000000000000000000000000000000000000
		a[i]+=a[i-1];
	}
	for(int i=1; i<=n; i++) {
		b[i]=read();
		add(i-1,i,b[i]);
		add(i,i-1,b[i]);
		b[i]+=b[i-1];
	}
	if(k==1) {
		for(int i=1; i<=n; i++) {
			int sum=max(a[n],b[n]);
			sum=max(sum,max(a[i],b[n]-b[i-1]));
			sum=max(sum,max(b[i],a[n]-a[i-1]));
			ans=min(ans,sum);
		}
		cout<<ans<<'\n';
	}
	if(k==2) {
		for(int i=1; i<=n; i++) {
			for(int j=i+1; j<=n; j++) {
				int sum=max(a[n],b[n]);
				sum=max(sum,max(a[i],b[n]-b[i-1]));
				sum=max(sum,max(b[j],a[n]-a[j-1]));
				sum=max(sum,max(a[j],b[n]-b[j-1]));
				sum=max(sum,max(b[i],a[n]-a[i-1]));
				sum=max(a[i]+a[n]-a[j-1]+b[j]-b[i-1],a[i]+a[n]-a[j-1]+b[j]-b[i-1]);
				sum=max(b[i]+b[n]-b[j-1]+a[j]-a[i-1],b[i]+b[n]-b[j-1]+a[j]-a[i-1]);
				ans=min(ans,sum);
			}
		}
		cout<<ans<<'\n';
	}
}
