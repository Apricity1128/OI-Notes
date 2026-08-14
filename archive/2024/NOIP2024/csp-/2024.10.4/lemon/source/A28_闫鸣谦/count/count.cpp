#include<iostream>
#include<cstdio>
using namespace std;
#define int long long
#define ll long long
ll mod=1e9+7;
ll ksm(ll a,ll b){
	int ans=1;
	while(b){
		if(b&1){
			ans*=a;
			ans%=mod;
			b>>=1;
		}
		a*=a;
		a%=mod;
		b>>=1;
	}
	return ans%mod;
}
signed main(){
	freopen("count.in","r",stdin);
	freopen("count.out","w",stdout);
	int T,n,m,k,t;
	cin>>T;
	while(T--){
		cin>>n>>m>>k>>t;
		for(int i=1;i<=t;i++){
			int x,y;
			cin>>x>>y;
		}
		if(n==1){
			if(k==2){
				cout<<ksm(2,m-t-1)%mod<<"\n";
				continue;
			}
			else{
				cout<<(m-3)*(m-4)/2%mod<<"\n";
				continue;
			}
		}
		if(m==1){
			if(k==2){
				cout<<ksm(2,n-t-1)%mod<<"\n";
				continue;
			}
			else{
				cout<<(n-3)*(n-4)/2%mod<<"\n";
				continue;
			}
		}
	}
	return 0;
}
