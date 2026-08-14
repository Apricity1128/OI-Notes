#include<bits/stdc++.h>
#define mod 1000000007
using namespace std;
inline int read(){
	int a=0;
	char ch=getchar();
	while(ch>'9'||ch<'0')ch=getchar();
	while('0'<=ch&&ch<='9')a=a*10+ch-48,ch=getchar();
	return a; 
}long long Pow(long long a,long long b){
	long long ans=1;
	while(b){
		if(b&1)ans=ans*a%mod;
		a=a*a%mod;b>>=1; 
	}return ans;
}int x[20005],y[20005];
bool vis[25][25];
int f[25][25];
bool chk(int i,int j,int k,int l){
	return (i==k&&abs(l-j)==1||l==j&&abs(i-k)==1);
}
int main(){
	freopen("count.in","r",stdin);
	freopen("count.out","w",stdout);
	int T=read();
	long long in2=Pow(2,mod-2),in6=Pow(6,mod-2);
//	cout<<114<<endl;
	while(T--){
		long long n,m;
		int t,k;
		n=read(),m=read(),k=read(),t=read();
		if(n*m<=k){
			printf("0\n");
			continue;
		}for(int i=1; i<=t ;i++){
			scanf("%d%d",&x[i],&y[i]);
		}
		if(n<=20&&m<=20){
			memset(vis,0,sizeof vis);
			for(int i=1; i<=t ;i++)vis[x[i]][y[i]]=1;
			if(k==2){
				long long ans=0;
				for(int i=1; i<=n; i++){
					for(int j=1; j<=m; j++){
						if(vis[i][j])continue;
						for(int k=1; k<=n; k++){
							for(int l=1; l<=m; l++){
								if(vis[k][l]||i==k&&j==l)continue;
								if(chk(i,j,k,l)){
									continue;
								}ans++;
							}
						}
					}
				}printf("%lld\n",ans*in2%mod);
			}else if(k==3){
				long long ans=0;
				for(int i=1; i<=n; i++){
					for(int j=1; j<=m; j++){
						if(vis[i][j])continue;
						for(int k=1; k<=n; k++){
							for(int l=1; l<=m; l++){
								if(vis[k][l]||i==k&&j==l)continue;
								if(chk(i,j,k,l)){
									continue;
								}for(int o=1; o<=n; o++){
									for(int p=1; p<=m; p++){
										if(vis[o][p]||o==i&&p==j||o==k&&p==l){continue;}
										if(chk(i,j,o,p)||chk(k,l,o,p)){continue;}
										ans++;
									}
								}
							}
						}
					}
				}printf("%lld\n",ans*in6%mod);
			}
			
		}
		else 
		if(!t){
//			cout<<114<<endl;
			
			if(k==2){
				long long tmp=n*m%mod;
				long long ans=tmp*(tmp-1)%mod*in2%mod;
				long long tt=((n-1)*m%mod+(m-1)*n%mod)%mod;
				ans=(ans-tt%mod+mod)%mod;
				printf("%lld\n",ans);
			}else{
				long long tmp=n*m%mod;
				long long ans=tmp*(tmp-1)%mod*in2%mod;
				long long tt=((n-1)*m%mod+(m-1)*n%mod)%mod;
				ans=(ans-tt%mod+mod)%mod*(tmp-2)%mod;
				
				printf("%lld\n",ans);
			}
		}
	}
	return 0;
} /*
.*.*
..*.

..........
..........
..........

10
3 10 3 0
2850
a*b:(n-a+1)*(n-b+1);


*/
