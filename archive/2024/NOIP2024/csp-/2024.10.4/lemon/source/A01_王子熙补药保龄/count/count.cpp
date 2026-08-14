#include<iostream>
#include<cstdio>
#include<cstring>
#include<cstdlib>
#include<ctime>
#include<algorithm>
#include<cmath>
#include<vector>
#include<map>
#include<queue>
#include<stack>
#include<string>
#define ll long long
#define bug cout<<"bug"<<"\n"
#define mk make_pair
#define fi first
#define se second
#define pii pair<ll,ll>
#define fo(i,a,b) for(ll i=a;i<=b;i++)
#define rfo(i,a,b) for(ll i=a;i>=b;i--)
#define ls (p<<1)
#define rs (p<<1|1)
using namespace std;
const ll maxn=1e6+100;
const ll inf=0x3f3f3f3f3f3f3f3f;
const double eps=1e-9;
const ll mod=1e9+7;
inline ll rd(){ll x=0,f=1;char ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-') f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9'){x=x*10+ch-'0';ch=getchar();}
	return x*f;
}
void fill(){
	freopen("count.in","r",stdin);
	freopen("count.out","w",stdout);
}
ll T;
ll n,m,k,t;
ll a[1005][1005];
ll dx[5]={0,1,-1,0,0};
ll dy[5]={0,0,0,-1,1};
ll need(ll x,ll y){
	ll sum=0;
	for(ll i=1;i<=4;i++){
		ll xx=x+dx[i],yy=y+dy[i];
		if(xx<1||yy<1||xx>n||yy>m||a[xx][yy]) continue;
		sum++;
	}
	return sum;
}
ll power(ll a,ll b){
	ll sum=1;
	while(b){
		if(b&1) sum=sum*a%mod;
		a=a*a%mod;
		b>>=1;
	}
	return sum;
} 
void case1(){
	for(ll i=1;i<=n;i++){
		for(ll j=1;j<=m;j++){
			a[i][j]=0;
		}
	}
	for(ll i=1,x,y;i<=t;i++){x=rd(),y=rd();a[x][y]=1;}
	ll ans=0;
	if(k==2){
		for(ll i=1;i<=n;i++){
			for(ll j=1;j<=m;j++){
				if(!a[i][j]){
					ans+=(m*n-t-need(i,j)-1);
				}
			}
		}
		cout<<ans/2<<"\n"; 
	} 
	if(k==3){
		for(ll i=1;i<=n;i++){
			for(ll j=1;j<=m;j++){
				if(!a[i][j]){
					a[i][j]=1;
					ll cnt=1; 
					for(ll ii=1;ii<=4;ii++){
						ll xx=i+dx[ii],yy=j+dy[ii];
						if(xx<1||yy<1||xx>n||yy>m||a[xx][yy]) continue;
						a[xx][yy]=2;
						cnt++;
					}
					for(ll px=1;px<=n;px++){
						for(ll py=1;py<=m;py++){
							if(!a[px][py]){
					//			cout<<i<<"  "<<j<<"  "<<px<<"  "<<py<<"  "<<m*n-t-cnt-need(px,py)-1<<"  "<<cnt<<"\n";
								ans+=(m*n-t-cnt-need(px,py)-1);
							}
						}
					}
					a[i][j]=0;
					for(ll ii=1;ii<=4;ii++){
						ll xx=i+dx[ii],yy=j+dy[ii];
						if(xx<1||yy<1||xx>n||yy>m) continue;
						if(a[xx][yy]==2) a[xx][yy]=0;
					}
				}
			}
		}
		cout<<ans/6<<"\n";
	}
}
ll po[maxn];
void case2(){
	for(ll i=1,x;i<=t;i++) x=rd(),po[i]=rd();
	sort(po+1,po+t+1);
	po[t+1]=m+1;
	if(k==2){
		ll st=0;
		for(ll i=1;i<=t+1;i++){
			if(po[i]-po[i-1]>=3){
				st+=(po[i]-po[i-1]-2);
			}
		}
		cout<<((m-t)*(m-t-1)%mod*power(2,mod-2)%mod-st+mod)%mod<<"\n";
	}  
	if(k==3){
		ll st=0;
		for(ll i=1;i<=t+1;i++){
			if(po[i]-po[i-1]>=4){
				st+=(po[i]-po[i-1]-3);
			}
		}
		ll sst=0;
		for(ll i=1;i<=t+1;i++){
			if(po[i]-po[i-1]>=3){
				sst+=(po[i]-po[i-1]-2)*(m-t-2);
			}
		}
		cout<<((m-t)*(m-t-1)%mod*(m-t-2)%mod*power(6,mod-2)%mod-(sst-st)+mod)%mod<<"\n"; 
	}
}
void case3(){
	for(ll i=1;i<=n;i++){
		for(ll j=1;j<=m;j++){
			a[i][j]=0;
		}
	}
	for(ll i=1,x,y;i<=t;i++){x=rd(),y=rd();a[x][y]=1;}
	ll ans=0;
	for(ll i=1;i<=n;i++){
		for(ll j=1;j<=m;j++){
			if(!a[i][j]){
				ans+=(m*n-t-need(i,j)-1);
			}
		}
	}
	cout<<(ans/2)%mod<<"\n";  
}
void case4(){
	ll ans=((4*m*n%mod-12)+(2*m+2*n-8)*(m*n%mod-4)%mod+((m-2)*(n-2)%mod)*(m*n%mod-5)%mod)%mod;
	cout<<(ans*power(2,mod-2)%mod)<<"\n";
}
void case5(){
	cout<<"\n";
}
int main(){
	fill();
	T=rd();
	while(T--){
		n=rd(),m=rd(),k=rd(),t=rd();
		if(n<=20&&m<=20){case1();continue;}//24  样例124 
		if(n==1){case2();continue;}//8
		if(n<=1000&&m<=1000&&k==2){case3();continue;}
		if(t==0&&k==2){case4();continue;}
		if(t==0&&k==3){case5();continue;}
	}
	return 0;
}
