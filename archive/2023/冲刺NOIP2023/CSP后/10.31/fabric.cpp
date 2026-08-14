#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(c<'0'||c>'9') tag=(c=='-'?-1:1),c=getchar();
	while(c>='0'&&c<='9') h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("fabric.in","r",stdin);
	freopen("fabric.out","w",stdout);
}
const int N=2050;
int a[N][N],f[N][N];
//void init(){
//	for(int i=1;i<=n;i++) st[i][0]=a[i];
//	for(int j=1;j<=12;j++) {
//		for(int i=1;i+(1<<j)-1<=n;i++) {
//			st[i][j]=min(st[i][j-1],st[i+(1<<(j-1))][j-1]);
//		}
//	}
//}
//int ask(int l,int r){
//	if(r<l) return 0;
//	int k=log2(r-l+1);
//	return min(st[l],)
//}
signed main(){
	fil();
	int n=read(),m=read(),k=read();
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=m;j++) {
			a[i][j]=read();
		}
	}
	//f[i][j]:(i,j) down max
	//f[i][j]=f[i+1][j]+[a[i][j]=0]
	for(int i=n;i>=1;i--) {
		for(int j=1;j<=m;j++) {
			if(a[i][j]==0) f[i][j]=f[i+1][j]+1;
			else f[i][j]=0;
		}
	}
	int ans=0;
	for(int i=1;i<=n;i++) {
		for(int r=1;r<=m;r++) {
			int minn=f[i][r];
			for(int l=r;l>=1;l--) {
				if(f[i][l]==0) break;
				minn=min(minn,f[i][l]);
				int high=((k+r-l)/(r-l+1)); 
				if(high>minn) {
				}
				else ans+=(minn-high+1);
			}
		}
	} 
	cout<<ans;
	return 0;
}


