#include <iostream>
#include <cstdio>
#include <bits/stdc++.h>
const int P=1e9+7;
using namespace std;
int T;
long long n,m,k,t;
int main(){
	freopen("count.in","r",stdin);
	freopen("count.out","w",stdout);
	scanf("%d",&T);
	while(T--){
		scanf("%lld%lld%lld%lld",&n,&m,&k,&t);
		if(t==0){
			if(k==2){
				long long ans=0,c;
				long long j=(n*m)%P;
				//cout<<j<<" ";
				if(j%2==0){
					c=(j/2*(j-1))%P;
				}
				else{
					c=((j-1)/2*j)%P;
				}
				//cout<<c; 
				ans=((c-2*j+n+m)%P+P)%P;
				cout<<ans<<endl;
			}
			if(k==3){
				long long ans=0,c;
				long long j=(n*m)%P;
				//cout<<j<<" ";
				c=(j*(j-1)/2*(j-2)/3)%P;
				long long u=(2*(j-n-m)%P);
				long long i=(4*(n-1)%P)*(m-1)%P;
				ans=((c-((j-2)*((2*j-n-m)%P)%P)+u+i+P))%P;
				cout<<ans<<endl;
			}
		}
	}
	return 0;
}
