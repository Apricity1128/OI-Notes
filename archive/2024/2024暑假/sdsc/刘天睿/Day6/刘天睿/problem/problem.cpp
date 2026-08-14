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
	freopen("problem.in","r",stdin);
	freopen("problem.out","w",stdout);
}
int n;
const int N=5e3+505,M=1e6+105;
int f[2][N];
int a[M];
void work1() {
	int ans=0;
	for(int i=n;i>=1;i--) {
		for(int j=1;j<=a[i];j++) {
			if(a[i+1]!=0) f[i%2][j]=f[(i+1)%2][(j%a[i])%a[i+1]]+j%a[i];
			else f[i%2][j]=j%a[i];
//			cout<<i<<" "<<j<<" "<<f[i][j]<<endl;
			if(i==1) ans=max(ans,f[i%2][j]);
		}
	}
	cout<<ans<<endl;
}
//int f[2][M]; //
void work2() {
//	for(int i=1;i)
//	for(int i=100;i>=1;i--) {
//		for(int j=1;j<=a[i];j++) {
//			if(a[i+1]!=0) f[i%2][j]=f[(i+1)%2][(j%a[i])%a[i+1]]+j%a[i];
//			else f[i%2][j]=j%a[i];
//			if(i==1) ans=max(ans,f[i%2][j]);
//		}
//	}
//	for(int i=101;i<=)		
}
signed main() {
	fil();
	n=read();
	for(int i=1;i<=n;i++) a[i]=read();
	if(n<=5000) {
		work1();
	}else{
		work2();
	} 
//	return 0;
}

