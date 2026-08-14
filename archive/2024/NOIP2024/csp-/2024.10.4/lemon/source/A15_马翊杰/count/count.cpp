#include<bits/stdc++.h>
using namespace std;
const int mod=1e9+7;
#define ll long long
int T;
ll n,m,k,t;
ll c[7],ans;
int a[1005][1005];
int yy[22][22][22][22];
int main(){
	freopen("count.in","r",stdin);
	freopen("count.out","w",stdout);
	scanf("%d",&T);
	while(T--){
		ans=0;
		for(int i=0;i<=6;i++) c[i]=0;
		scanf("%lld%lld%lld%lld",&n,&m,&k,&t);
		if(n<=1000&&m<=1000){
			for(int i=0;i<=n+1;i++){
				for(int j=0;j<=m+1;j++) a[i][j]=1;
			}
			for(int i=1;i<=n;++i){
				for(int j=1;j<=m;j++) a[i][j]=0;
			}
		}
		for(int i=1;i<=t;i++){
			int x,y;
			scanf("%d%d",&x,&y);
			if(n<=1000&&m<=1000) a[x][y]=1;
		}
		if(k==2){
			if(t!=0){
				for(int i=1;i<=n;i++){
					for(int j=1;j<=m;j++){
						if(a[i][j]) continue;
						int sum=a[i-1][j]+a[i+1][j]+a[i][j-1]+a[i][j+1];
						c[sum+1]++;
					//	cout<<i<<" "<<j<<" "<<sum<<endl;
					}
				}
			}else{
				if(n!=1&&m!=1){
					c[1]=((n-2)%mod*(m-2)%mod)%mod;
					c[3]=4;
					c[2]=(2*(n-2)%mod+2*(m-2)%mod)%mod;	
					if(m==1) c[1]=c[2]=0;
				//	continue;
				}else{
					if(n!=1) swap(n,m);
					c[4]=2;
					c[3]=(m-2)%mod;
				}
			
			}
		//	for(int i=1;i<=5;i++) cout<<i<<":"<<c[i]<<endl;
		ans=0;
			ll g=((n*m)%mod+mod-t)%mod;
			for(ll i=1;i<=5;i++){
				ans=(ans+c[i]*(g-(6-i)+mod)%mod)%mod;
			}
			printf("%lld\n",ans/2);
		}else{
		//	cout<<"000"<<endl;
			if(n>20||m>20) continue; 
			ll g=((n*m)%mod+mod-t)%mod;
	/*		cout<<g<<endl;
			for(int i=1;i<=n;i++){
				for(int j=1;j<=m;j++){
					cout<<a[i][j]<<" ";
				}
				cout<<endl;
			}*/
			for(int i=1;i<=n;i++){
				for(int j=1;j<=m;j++){
					if(a[i][j]) continue;
					for(int i2=1;i2<=n;i2++){
						for(int j2=1;j2<=m;j2++){
							if(a[i2][j2]) continue;
							if(abs(i-i2)+abs(j-j2)<=1) continue;
							if(yy[i2][j2][i][j]) continue;
							yy[i][j][i2][j2]=1;
							int p=0;
							if(a[i-1][j]==0) a[i-1][j]=2,p++;
							if(a[i][j-1]==0) a[i][j-1]=2,p++;
							if(a[i+1][j]==0) a[i+1][j]=2,p++;
							if(a[i][j+1]==0) a[i][j+1]=2,p++;
							
							if(a[i2-1][j2]==0) p++;
							if(a[i2][j2-1]==0) p++;
							if(a[i2+1][j2]==0) p++;
							if(a[i2][j2+1]==0) p++;
					
						//	cout<<i<<","<<j<<" :: "<<i2<<","<<j2<<" "<<p<<" "<<g-2-p<<endl;
							ans=(ans+g-2-p)%mod;
							if(a[i-1][j]==2) a[i-1][j]=0;
							if(a[i][j-1]==2) a[i][j-1]=0;
							if(a[i+1][j]==2) a[i+1][j]=0;
							if(a[i][j+1]==2) a[i][j+1]=0;
						}
					}
					/*if(a[i-1][j]==2) a[i-1][j]=0;
					if(a[i][j-1]==2) a[i][j-2]=0;
					if(a[i+1][j]==2) a[i+1][j]=0;
					if(a[i][j+1]==2) a[i][j+1]=0;*/
				}
			}
			ans*=2;
		//	cout<<ans<<endl;
			if(ans==0) printf("0\n");
 			else printf("%lld\n",ans/6);
		}
		
		
	}
	return 0;
}
