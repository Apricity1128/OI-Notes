#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int N=2e6+100,mod=1e9+7;;
int n;
int a[N][3],prime[N],cnt;
bool p[N];
int main(){
	cin>>n;
	for(int i=1;i<=2000;i++) p[i]=1;
	p[2]=1;
	for(int i=2;i<=2000;i++) {
		if(p[i]!=0) prime[++cnt]=i;
		for(int j=1;j<=cnt&&prime[j]*i<=n;j++) {
			p[i*prime[j]]=0;
			if(i%prime[j]==0) {
				break;
			}
		}
	}
	for(int i=1;i<=n;i++) {
		for(int j=2;j<=cnt;j++) {
			a[j][i%3]=0;
			if(p[j]==0) continue;
			int c=i;
			while(c&&c%j==0) {
				if(c%j==0&&c) {
					c=c/j;
					a[j][i%3]++;
				}else{
					break;
				}
			} 
		}	
		for(int j=2;j<=cnt;j++) a[j][i%3]=(a[j][i%3]%mod+a[j][(i+1)%3]%mod+a[j][(i+2)%3]%mod)%mod;

	}
	ll ans=1;
	for(int i=1;i<=2000;i++) {
		if(!a[i][n%3]) continue;
		ans=(ans%mod*(a[i][n%3]+1)%mod)%mod;
	}
	cout<<ans%mod<<endl;
	return 0;
}

