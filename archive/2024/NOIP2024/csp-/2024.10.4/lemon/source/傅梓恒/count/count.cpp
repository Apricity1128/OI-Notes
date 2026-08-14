#include<cstdio>
#include<cstring>
#include<iostream>
using namespace std;
typedef long long ll;
const int N=2e4+100;
const int M=1e3+100;
const int mod=1e9+7;
const int dx[]={0,1,0,-1,0};
const int dy[]={0,0,1,0,-1};
#define bug cout<<"tmcac??"<<endl; 
int T;
int n,m,k,t;
int pla[N];
int col[M][M];
struct node{
	int x,y;
}b[N];
int blk[N];
ll ans=0;
int s1[M];
ll ksm(ll x,ll y){
	ll sum=1;
	while(y){
		if(y&1) sum=sum*x%mod;
		x=x*x%mod;
		y>>=1;
	} 
	return sum%mod; 
}
void calc1(){ 
	memset(col,0,sizeof(col));
	for(int i=1;i<=t;i++){
		col[b[i].x][b[i].y]=1;
	}
	for(int i=0;i<=n+1;i++){
		col[i][0]=col[i][m+1]=1;
	}
	for(int i=0;i<=m+1;i++){
		col[0][i]=col[n+1][i]=1;
	}
	int sum=0;
	for(int i=0;i<=n+1;i++){
		for(int j=0;j<=m+1;j++){
			sum+=col[i][j];
		}
	}
	for(int i=1;i<=n;i++){
		for(int j=1;j<=m;j++){
			if(col[i][j]==1) continue;
			int s=0;
			for(int k=0;k<=4;k++){
				if(!col[i+dx[k]][j+dy[k]]) s++;
			} 
			ans=(ans+(((n+2)*(m+2))-(sum+s)))%mod;
			//cout<<i<<" "<<j<<" "<<s<<" "<<sum<<" "<<((n+2)*(m+2))-(sum+s)<<" "<<ans<<endl;
		}
	}
}
void calc2(){
	memset(col,0,sizeof(col));
	for(int i=1;i<=t;i++){
		col[b[i].x][b[i].y]=1;
	}
	for(int i=0;i<=n+1;i++){
		col[i][0]=col[i][m+1]=1;
	}
	for(int i=0;i<=m+1;i++){
		col[0][i]=col[n+1][i]=1;
	}
	int sum=0;
	for(int i=0;i<=n+1;i++){
		for(int j=0;j<=m+1;j++){
			sum+=col[i][j];
		}
	}
	for(int i=1;i<=n;i++){
		for(int j=1;j<=m;j++){
			if(col[i][j]) continue;
			for(int k=1;k<=n;k++){
				for(int l=1;l<=m;l++){
					if(k==i&&l==j) continue;
					if(((k==i+1||k==i-1)&&(j==l))||((l==j+1||l==j-1)&&(i==k))) continue;
					if(col[k][l]) continue;
					int s=0;
					for(int g=0;g<=4;g++){
						if(!col[i+dx[g]][j+dy[g]]){
							col[i+dx[g]][j+dy[g]]=2;
							s++;
						}
					}
					for(int g=0;g<=4;g++){
						if(!col[k+dx[g]][l+dy[g]]){
							col[k+dx[g]][l+dy[g]]=2;
							s++;
						}
					}
					ans=(ans+(((n+2)*(m+2))-(sum+s)))%mod;
					for(int g=0;g<=4;g++){
						if(col[i+dx[g]][j+dy[g]]==2){
							col[i+dx[g]][j+dy[g]]=0;
						}
					}
					for(int g=0;g<=4;g++){
						if(col[k+dx[g]][l+dy[g]]==2){
							col[k+dx[g]][l+dy[g]]=0;
						}
					}
					//cout<<i<<" "<<j<<" "<<k<<" "<<l<<" "<<((n+2)*(m+2))-(sum+s)<<" "<<sum<<" "<<s<<" "<<ans<<endl;
				}
			}
		}
	}
}
void calc3(){
	int cntt=0,summ=0;
	b[t+1].x=0;
	b[t+1].y=m+1;
	for(int i=1;i<=t+1;i++){
		if(b[i].y-b[i-1].y-1<=0) continue;
		blk[++cntt]=b[i].y-b[i-1].y-1;
		summ+=blk[cntt];
	}
	ans=(summ*summ)%mod;
	for(int i=1;i<=cntt;i++){
		ans=(ans-(blk[i]*blk[i])+mod)%mod;
	}
	for(int i=1;i<=cntt;i++){
		if(blk[i]<=2) continue;
		ans=(ans+(2*(blk[i]-2)+(blk[i]-2)*(blk[i]-3))%mod)%mod;
	}
	ans=ans*500000004%mod;
}
void calc4(){
	int cntt=0,summ=0;
	b[t+1].y=0;
	b[t+1].x=n+1;
	for(int i=1;i<=t+1;i++){
		if(b[i].x-b[i-1].x-1<=0) continue;
		blk[++cntt]=b[i].x-b[i-1].x-1;
		summ+=blk[cntt];
	}
	ans=(summ*summ)%mod;
	for(int i=1;i<=cntt;i++){
		ans=(ans-(blk[i]*blk[i])+mod)%mod;
	}
	for(int i=1;i<=cntt;i++){
		if(blk[i]<=2) continue;
		ans=(ans+(2*(blk[i]-2)+(blk[i]-2)*(blk[i]-3))%mod)%mod;
	}
	ans=ans*500000004%mod;
}
void calc5(){
	ans=((n*m-3)*4%mod+(n*m-4)*(2*n+2*m-8)%mod+(n*m-5)*(n-2)%mod*(m-2)%mod)%mod;
}
int main(){
	freopen("count.in","r",stdin);
	freopen("count.out","w",stdout);
	//cout<<ksm(2,mod-2)<<" "<<ksm(6,mod-2)<<endl;
	scanf("%d",&T);
	while(T--){
		ans=0;
		scanf("%d%d%d%d",&n,&m,&k,&t);
		for(int i=1;i<=t;i++){
			scanf("%d%d",&b[i].x,&b[i].y);
		}
		if(k==2&&n==1){
			calc3();
			printf("%lld\n",ans%mod);
		}
		else if(k==2&&m==1){
			calc4();
			printf("%lld\n",ans%mod);
		}
		else if(k==2&&n<=1000&&m<=1000){
			calc1();
			printf("%lld\n",ans*500000004%mod);
		}
		else if(k==3&&n<=20&&m<=20){
			calc2();
			printf("%lld\n",ans*166666668%mod);
		}
		else if(k==2&&t==0){
			calc5();
			printf("%lld\n",ans*500000004%mod);
		}
	}
	return 0;
}
/*
10
2 4 2 4
1 1
1 3
2 1
2 4
2 4 3 3
1 2
2 3
1 4
1 1 3 0
3 4 2 0
3 2 2 1
1 2
4 2 3 0
2 3 2 0
5 4 3 3
2 4
1 3
1 1
4 5 2 2
1 4
2 1
3 1 2 0

*/
