#include<bits/stdc++.h>
using namespace std;
#define ll long long
long long n,m;
int x,y,T,t,k;
int vis[1005][1005];
long long ans,mod=1e9+7;
long long C(long long a){
	return a*(a-1)*(a-2)/6;
}
int main(){
	freopen("count.in","r",stdin);
	freopen("count.out","w",stdout);
	scanf("%d",&T);
	while(T--){
		memset(vis,0,sizeof(vis));
		scanf("%lld %lld %d %d",&n,&m,&k,&t);
		for(int i=1;i<=t;i++){
			scanf("%d %d",&x,&y);
			vis[x][y]=1;
		}
		ans=0;
		if(t==0){
			if(k==2){
				ans=(n*m-3)%mod*2%mod;
				ans=(ans+(n-2)*((n*m-4)%mod)%mod)%mod;
				ans=(ans+(m-2)*((n*m-4)%mod)%mod)%mod;
				ans=(ans+(m-2)*(n-2)*(m*n-5)/2%mod)%mod;
			}
			else{
				ans=C(m*n)-(n-2)*m-(m-2)*n-(m-1)*(n-1)*4;
				ans=ans-8*(m*n-5)-(n-3+m-3)*2*(m*n-6)+(m-2+n-2)*2*(m*n-7);
				ans=ans-((n-3)*(m-2)+(m-3)*(n-2))*(m*n-8);
				ans=ans%mod;
			}
		}
		else{
			if(k==2){
				for(int i=1;i<=n;i++){
					for(int j=1;j<=m;j++){
						if(vis[i][j]==0){
							int p=5;
							if(i==1){
								p--;
							}
							if(j==1){
								p--;
							}
							if(i==n){
								p--;
							}
							if(j==m){
								p--;
							}
							if(vis[i-1][j]==1){
								p--;
							}
							if(vis[i+1][j]==1){
								p--;
							}
							if(vis[i][j-1]==1){
								p--;
							}
							if(vis[i][j+1]==1){
								p--;
							}
							ans=ans+(n*m-t-p);
						}
					}
				}
				ans=ans/2;
				ans=ans%mod;
			}
		}
		printf("%lld\n",ans);
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}
