#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("way.in","r",stdin);
	freopen("way.out","w",stdout);
}
const int N=1e3+105;
int a[N][N];
int n,m,q;
int sumh[N],sumh1[N],suml[N],suml1[N],sumh2[N],suml2[N];
signed main() {
	fil();
	n=read(),m=read(),q=read();
	int sum=0;
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=m;j++) {
			a[i][j]=read();
		}
	}	
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=m;j++) {
			sumh[i]+=a[i][j];
		}
	}
	for(int j=1;j<=m;j++) {
		for(int i=1;i<=n;i++) {
			suml[j]+=a[i][j];
		}
	}
	sum=0;
	for(int i=1;i<=n;i++) {
		sumh1[i]=sumh1[i-1]+sum;
		sum+=sumh[i];
	}
	sum=0;
	int ansh=1e18,ansl=1e18,ans=1e18;
	for(int i=n;i>=1;i--) {
		sumh2[i]=sumh2[i+1]+sum;
		sum+=sumh[i];
		ansh=min(ansh,sumh1[i]+sumh2[i]);
	}
	sum=0;
	for(int j=1;j<=m;j++) {
		suml1[j]=suml1[j-1]+sum;
		sum+=suml[j];
	}
	sum=0;
	for(int j=m;j>=1;j--) {
		suml2[j]=suml2[j+1]+sum;
		sum+=suml[j];
		ansl=min(ansl,suml1[j]+suml2[j]);
		ans=min(ans,ansl+ansh);
	}
	printf("%lld\n",ans);	
	while(q--) {
		int x=read(),y=read(),w=read();
		a[x][y]=w;
		suml[y]=0;
		for(int i=1;i<=n;i++) {
			suml[y]+=a[i][y];
		}
		sumh[x]=0;
		for(int j=1;j<=m;j++) {
			sumh[x]+=a[x][j];
		}
		sum=0;
		for(int i=1;i<=n;i++) {
			sumh1[i]=sumh1[i-1]+sum;
			sum+=sumh[i];
		}
		sum=0;
		int ansh=1e18,ansl=1e18,ans=1e18;
		for(int i=n;i>=1;i--) {
			sumh2[i]=sumh2[i+1]+sum;
			sum+=sumh[i];
			ansh=min(ansh,sumh1[i]+sumh2[i]);
		}
		sum=0;
		for(int j=1;j<=m;j++) {
			suml1[j]=suml1[j-1]+sum;
			sum+=suml[j];
		}
		sum=0;
		for(int j=m;j>=1;j--) {
			suml2[j]=suml2[j+1]+sum;
			sum+=suml[j];
			ansl=min(ansl,suml1[j]+suml2[j]);
			ans=min(ans,ansl+ansh);
		}
		printf("%lld\n",ans);
	}
	return 0;
}

