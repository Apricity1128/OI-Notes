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

int n,mod;
const int N=605;
int a[N][N];
int gauss() {
	int tag=1;
	for(int i=1;i<=n;i++) {
		for(int j=i+1;j<=n;j++) {
			while(a[i][i]) {
				int q=a[j][i]/a[i][i];
				for(int k=i;k<=n;k++) a[j][k]=(a[j][k]-q*a[i][k]%mod+mod)%mod;
				swap(a[i],a[j]);tag^=1;
			}
			swap(a[i],a[j]);tag^=1;
		}
	}
	int ans=1;
	for(int i=1;i<=n;i++) ans=ans*a[i][i]%mod;
	if(tag==1) return ans%mod;
	else return (mod-ans+mod)%mod;
}
signed main() {
//	fil();
	n=read(),mod=read();
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=n;j++) a[i][j]=read()%mod;
	}
	cout<<gauss()%mod<<endl;
	return 0;
}
