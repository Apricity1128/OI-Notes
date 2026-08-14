#include <bits/stdc++.h>
#define int long long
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
	freopen("array.in","r",stdin);
	freopen("array.out","w",stdout);
}
const int N=255;
int s[N][N][N],f[2][N][N];
int a[N],b[N],c[N],va[N],vb[N],vc[N];
signed main(){
//	fil();
	int n=read(),tot=0;
	for(int i=1;i<=n;i++) a[i]=read(),va[i]=a[i],tot+=a[i];
	for(int i=1;i<=n;i++) b[i]=read(),vb[i]=b[i],tot+=b[i];
	for(int i=1;i<=n;i++) c[i]=read(),vc[i]=c[i],tot+=c[i];
	sort(va+1,va+1+n);
	int t1=unique(va+1,va+1+n)-va-1;
	for(int i=1;i<=n;i++) a[i]=lower_bound(va+1,va+1+t1,a[i])-va;
	sort(vb+1,vb+1+n);
	int t2=unique(vb+1,vb+1+n)-vb-1;
	for(int i=1;i<=n;i++) b[i]=lower_bound(vb+1,vb+1+t2,b[i])-vb;
	sort(vc+1,vc+1+n);
	int t3=unique(vc+1,vc+1+n)-vc-1;
	for(int i=1;i<=n;i++) c[i]=lower_bound(vc+1,vc+1+t3,c[i])-vc;
	for(int i=1;i<=n;i++) ++s[a[i]][b[i]][c[i]];
	int p=0;
	for(int i=1;i<=t1;i++) {
		for(int j=1;j<=t2;j++) {
			for(int k=1;k<=t3;k++) {
				s[i][j][k]+=s[i][j-1][k]+s[i][j][k-1]-s[i][j-1][k-1];
			}
		}
		for(int j=1;j<=t2;j++) {
			for(int k=1;k<=t3;k++) {
				s[i][j][k]+=s[i-1][j][k];
			}
		}
	}
	for(int i=1;i<=t1;i++) {
		p^=1;
		for(int j=1;j<=t2;j++) {
			for(int k=1;k<=t3;k++) {
				f[p][j][k]=1e18;
				f[p][j][k]=min(f[p][j][k],f[p^1][j][k]+(va[i]+vb[j]+vc[k])*(s[i][j][k]-s[i-1][j][k]));
				f[p][j][k]=min(f[p][j][k],f[p][j-1][k]+(va[i]+vb[j]+vc[k])*(s[i][j][k]-s[i][j-1][k]));
				f[p][j][k]=min(f[p][j][k],f[p][j][k-1]+(va[i]+vb[j]+vc[k])*(s[i][j][k]-s[i][j][k-1]));
			}
		}
	}
	cout<<f[p][t2][t3]-tot<<"\n";
	return 0;
}



