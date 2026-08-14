#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(c<'0'||c>'9') tag=(c=='-'?-1:1),c=getchar();
	while(c>='0'&&c<='9') h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("lamp.in","r",stdin);
	freopen("lamp.out","w",stdout);
}
const int N=2e5+500;
int a[N],b[N],f[N],g[N];
int main(){
	fil();
	int n=read();
	for(int i=1;i<=n;i++) a[i]=read(),b[i]=(a[i]^a[i-1]);
	b[1]=0;
	for(int i=1;i<=n;i++) {
		if(a[i]!=a[i-1]) f[i]=f[i-1]+1;
		else f[i]=1;
	} 
	for(int i=n;i>=1;i--) {
		if(a[i]!=a[i+1]) g[i]=g[i+1]+1;
		else g[i]=1;
	}
	int ans=0;
	for(int i=1;i<=n;) {
		int j=0;
		for(j=i+1;j<=n;j++) {
			if(b[j]==0) break;
		}
//		cout<<i<<" "<<j<<" "<<f[i-1]<<" "<<g[j]<<endl;
		ans=max(ans,f[i-1]+g[j]+j-i);		i=j;

	}
	cout<<ans;
//	int left=0,sum=0,pre=0,nxt=0,ans=0;
//	for(int i=1;i<=n;i++) {
//		if(b[i]==0) {
//			int t1=0,t2=0;
//			if(b[i+1]==0) t1=1,b[i+1]=1;
//			if(b[i-1]==0) t2=1,b[i-1]=1;
//			nxt=0,pre=0;
//			for(int j=i-1;j>=1;j--) {
//				if(b[j]==1) pre++;
//				if(b[j]==0) {
//					pre++;
//					break;
//				}
//			}
//			for(int j=i+1;j<=n;j++) {
//				if(b[j]==1) nxt++;
//				if(b[j]==0) {
//					nxt++;
//					break;
//				}
//			}
//			ans=max(ans,nxt+pre+1);
//			if(t1) b[i+1]=0;
//			if(t2) b[i-1]=0;
//		} 
//	} 
//	cout<<ans;
	return 0;
}


