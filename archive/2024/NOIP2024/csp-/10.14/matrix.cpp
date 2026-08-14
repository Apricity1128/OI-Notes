#include <bits/stdc++.h>
#define ll long long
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
	freopen("matrix.in","r",stdin);
	freopen("matrix.out","w",stdout);
}
int n,m,k;
const int N=1e6+500;
vector<int>a[N],cf[N];
//int a[N][N];/*zuihou gai*/
//int cf[N][N],sum[N];
int sum[N];
bool judge() {
	for(int i=1;i<=n-1;i++) {
		for(int j=1;j<=m;j++) {
			if(a[i][j]-a[i+1][j]!=a[i][1]-a[i+1][1]){
				return 0;
			}
		}
	}
	return 1;
}
void work() {
	n=read(),m=read(),k=read();
	for(int i=0;i<=n;i++) {
		a[i].clear();cf[i].clear();
	}
	for(int i=1;i<=n;i++) {
		a[i].resize(m+2);cf[i].resize(m+2);
	}
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=m;j++) a[i][j]=read();
	}
	while(n>k) {
		for(int j=1;j<=m;j++) {
			sum[j]+=cf[n][j];
			cf[n][j]=0;
			a[n][j]+=sum[j];
			if(a[n][j]!=0) {
				cf[n-1][j]-=(a[n][j]);
				cf[n-k][j]+=(a[n][j]);	
			}
		}
		n--;
	}
	for(int i=n;i>=1;i--) {
		for(int j=1;j<=m;j++) {
			sum[j]+=cf[i][j];
			cf[i][j]=0;
			a[i][j]+=sum[j];
		}
	}
	
	for(int i=0;i<=m;i++) sum[i]=0;
	while(m>k) {
		for(int i=1;i<=n;i++) {
			sum[i]+=cf[i][m];
			cf[i][m]=0;
			a[i][m]+=sum[i];
			if(a[i][m]!=0) {
				cf[i][m-1]-=(a[i][m]);
				cf[i][m-k]+=a[i][m];
			}
		}
		m--;
	} 
	for(int j=m;j>=1;j--) {
		for(int i=1;i<=n;i++) {
			sum[i]+=cf[i][j];
			cf[i][j]=0;
			a[i][j]+=sum[i];
		}
	}
//	for(int i=1;i<=n;i++) {
//		for(int j=1;j<=m;j++) {
//			cout<<a[i][j]<<" ";
//		}
//		cout<<endl;
//	}	
	if(judge()) {
		puts("YES");
	}else{
		puts("NO");
	}
	
	return ;
}
int main(){
	fil();
	int T=read();while(T--) work();
	return 0;
}

