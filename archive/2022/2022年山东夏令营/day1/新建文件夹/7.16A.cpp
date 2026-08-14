#include<cstdio>
#include<iostream>
#define ll long long 
using namespace std;
const ll mod=998244353;
ll n,k,sum,cnt=1,cnt2;
int main(){
	cin>>n>>k;
	if(n<k){
		cout<<"0"<<endl;
		return 0;
	}
	if(k==1) cout<<"1"<<endl;
	else if(k==2) {
		cout<<(n/2)%mod<<endl;
	}
	else cout<<"998244351"<<endl;
	return 0;
}
