#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int N=5e5+100,mod=1e9+7;
long long f[N];
int main(){
	freopen("starch.in","r",stdin);
	freopen("starch.out","w",stdout);
	int n;
	cin>>n;
	for(int i=1;i<n;i++){
		int u,v;
		scanf("%d%d",&u,&v);
	}
	f[0]=1;
	f[1]=1;
	for(int i=2;i<=n;i++) {
		for(int j=0;j<i;j++) {
			f[i]=(f[i]+(f[j]*f[i-j-1]%mod))%mod;
		}
	}
	cout<<f[n]%mod;
	return 0;
}

