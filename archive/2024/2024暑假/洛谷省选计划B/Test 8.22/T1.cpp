#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("ex_wind2.in","r",stdin);
	freopen("data.out","w",stdout);
}
const int N=5e6+500;
int phi[N],p[N],prime[N];
void pre_work() {
	int m=5e6+100,cnt=0;
	phi[1]=1;
	for(int i=2;i<=m;i++) {
		if(!p[i]) prime[++cnt]=i,phi[i]=i-1;
		for(int j=1;j<=cnt&&i*prime[j]<=m;j++)	{
			p[i*prime[j]]=1;
			if(i%prime[j]==0) {
				phi[i*prime[j]]=phi[i]*prime[j];
				break;				
			}
			phi[i*prime[j]]=phi[i]*phi[prime[j]];
		}
	}
}
int gcd(int a,int b) {
	if(b==0) return a;
	return gcd(b,a%b);
}
int n,c;
const int mod=1e9+7;
int a[N],ans[N];
namespace sub1{
	int t[N];
	struct node{
		int x,k,id;
	}ask[N];
	#define calc(i,j) (a[i]*a[j]%mod*phi[i*j]%mod)
	#define lowbit(x) (x&-x)
	void upd(int x,int k) {
		while(x<=n) t[x]=(t[x]+k)%mod,x+=lowbit(x);
	}
	int qry(int x) {
		int ans=0;
		while(x) ans+=t[x],ans%=mod,x-=lowbit(x);
		return ans%mod;
	}
	void work() {
		for(int i=1;i<=c;i++) {
			int x=read(),k=read();
			ask[i]=node{x,k,i};	
		}
		sort(ask+1,ask+1+c,[](node a,node b){
			return a.x<=b.x;
		});
		int pre=0;
		for(int z=1;z<=c;z++) {
			int x=ask[z].x,k=ask[z].k,id=ask[z].id;
			for(int i=pre+1;i<=x;i++) {
				for(int j=pre+1;j<=x;j++) {
					upd(gcd(i,j),calc(i,j));
//					t[gcd(i,j)]+=calc(i,j);
				}
			}
			if(pre!=x) 
			for(int i=1;i<=pre;i++) {
				for(int j=pre+1;j<=x;j++) {
					upd(gcd(i,j),calc(i,j));
				}
			}
			
			for(int i=pre+1;i<=x;i++) {
				for(int j=1;j<=pre;j++) {
					upd(gcd(i,j),calc(i,j));
				}
			}
			ans[id]=qry(k);
			pre=x;
		}
		for(int i=1;i<=c;i++) {
			printf("%lld\n",ans[i]%mod);
		}	
	}	
	
}
signed main(){
//	fil();
	c=read(),n=read();
	for(int i=1;i<=n;i++) {
		a[i]=read();
	} 
	pre_work();
	sub1::work();
	return 0;
}

