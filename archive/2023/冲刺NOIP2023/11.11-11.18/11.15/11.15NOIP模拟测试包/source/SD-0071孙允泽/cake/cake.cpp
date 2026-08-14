#include<cstdio>
#include<iostream>
#include<cstring>
#include<queue>
#define int long long
using namespace std;
inline int read(){
	int x=0; char ch=getchar();
	while(ch<'0'||ch>'9') ch=getchar();
	while(ch>='0'&&ch<='9') x=(x<<3)+(x<<1)+(ch^48),ch=getchar();
	return x;
}
const int N=4010;
int f[N][N];
int a[N];
int n;
void file(){
	freopen("cake.in","r",stdin);
	freopen("cake.out","w",stdout);
}
signed main(){
	file();
	n=read();
	for(int i=1;i<=n;i++) a[i]=read(),a[i+n]=a[i];
	if(n&1){
		for(int i=1;i<=2*n-1;i++) f[i][i]=a[i];
		for(int len=2;len<=2*n-1;len++){
			int r=len;
			for(int l=1;l<=2*n-1&&r<=2*n-1;l++,r=l+len-1){
				if((r-l+1)&1){
					f[l][r]=max(f[l+1][r]+a[l],f[l][r-1]+a[r]);
				}
				else{
					if(a[r]>a[l]) f[l][r]=f[l][r-1];
					else f[l][r]=f[l+1][r];
				}
			}
		}
		int ans=0;
		for(int i=1;i<=n;i++) ans=max(ans,f[i][i+n-1]);
		cout<<ans<<'\n';
		return 0;
	}else{
		for(int i=1;i<=2*n-1;i++) f[i][i]=0;
		for(int len=2;len<=2*n-1;len++){
			int r=len;
			for(int l=1;l<=2*n-1&&r<=2*n-1;l++,r=l+len-1){
				if((r-l+1)&1){
					if(a[r]>a[l]) f[l][r]=f[l][r-1];
					else f[l][r]=f[l+1][r];
				}
				else{
					f[l][r]=max(f[l+1][r]+a[l],f[l][r-1]+a[r]);
				}
			}
		}
		int ans=0;
		for(int i=1;i<=n;i++) ans=max(ans,f[i][i+n-1]);
		cout<<ans<<'\n';
		return 0;
	}
	return 0;
}
