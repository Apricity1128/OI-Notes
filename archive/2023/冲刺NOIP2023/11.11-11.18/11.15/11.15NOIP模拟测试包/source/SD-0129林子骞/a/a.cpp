#include<bits/stdc++.h>
using namespace std;
#define is ==
#define int long long
const int N=100;
int a[N];
signed main(){
	freopen("a.in","r",stdin);
	freopen("a.out","w",stdout);
	int n,s,m,k;cin>>n>>s>>m>>k;
	k%=n-1;
	for(int i=1;i<=n;i++)cin>>a[i];
	for(int i=1;i<=k;i++){
		swap(a[s],a[m]);
		for(int j=1;j<=n;j++)a[i-1]=a[i];
		a[n]=a[0];
	}
	for(int i=1;i<=n;i++)cout<<a[i]<<" ";
	return 0;
}
