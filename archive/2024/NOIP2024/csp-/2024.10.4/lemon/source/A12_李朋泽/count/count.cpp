#include<iostream>
#include<cstdio>
#include<cmath>
#include<map>
#include<cstring>
#define ll long long 
#define re register 
using namespace std;
const ll mod=1e9+7;
int T;
ll n,m,k,t;
ll f[1005][1005];
ll x[20005],y[20005];
ll ans=0;
int main(){
	freopen("count.in","r",stdin);
	freopen("count.out","w",stdout);
   scanf("%d",&T);
   while(T--){  
   	scanf("%lld%lld%lld%lld",&n,&m,&k,&t);
   	for(int i=1;i<=t;++i){
   		scanf("%lld%lld",&x[i],&y[i]);
	}
	for(int i=1;i<=n;++i){
		for(int j=1;j<=m;++j){
		   if(j+1<m)f[i][j]=(f[i][j]+(m-j-1))%mod;
		   if(i+1<=n){
		   	f[i][j]=(f[i][j]+m-1)%mod;
		   }
		   if(i+1<n){
		   	f[i][j]=(f[i][j]+(n-(i+1))*m)%mod;
		   }
		  //ans=(ans+f[i][j])%mod; 
		}
	} 
	if(k==2){
			for(int i=1;i<=n;++i){
		for(int j=1;j<=m;++j){
		  ans=(ans+f[i][j])%mod; 
		}
	} 
	}
	else {
		for(int i=1;i<=n;++i){
			for(int j=1;j<=m;++j){
				for(int k=j+2;k<=m;++k){
	               ans=(ans+f[i][k]-1)%mod;
				}
			   if(i+1<=n){
			   	for(int k=1;k<=m;++k){
			   		if(k==j) continue;
			   	if(k+1<j){
			   		ans=(ans+m-(k+1)-1)%mod;
				   }
				   else if(k+1>=j&&k+1<m) ans=(ans+m-(k+1))%mod;
				  if(i+1<n) ans=(ans+(m-1)+(n-(i+2))*m%mod)%mod;
			}      
			   }
			   if(i+1<n){
			   	for(int k=i+2;k<=n;++k){
			   		for(int o=1;o<=m;++o){
			   			ans=(ans+f[k][o])%mod;
					   }
				   }
			   }
			}
		}
	}
	printf("%lld\n",ans);  
   }
	return 0;
}
/*
6
1 5 8 99 44 55

ans:94
*/
