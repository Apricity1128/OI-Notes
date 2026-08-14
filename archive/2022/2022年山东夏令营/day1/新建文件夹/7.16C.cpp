#include<cstdio>
#include<iostream>
#define ll long long
using namespace std;
ll T,n,m,k,sum;
ll ksm(ll a,ll b){
	ll ans=1;
	while(b){
		if(b&1) ans=(ans*a);
		a=(a*a);
		b>>=1;
	}
	return ans;
}
int main(){
	cin>>T;
	while(T--){
		cin>>n>>m>>k;
		sum=((k+1)*n);
		for(ll i=2;i<=n;i++){
			ll p=(ksm(i,k+1)-1)/(i-1);
			sum=(sum+((p*(n/i))%m))%m;
		}
		cout<<sum%m<<endl;
		sum=0;
	}
	return 0;
}
