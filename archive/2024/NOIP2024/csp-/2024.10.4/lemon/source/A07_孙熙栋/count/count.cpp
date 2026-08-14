#include<bits/stdc++.h>
#define ll __int128
#define rd read()
#define for_(a,b,c) for(int a=b;a<=c;++a)
using namespace std;
	ll T,n,m,k,t;
	const int N=2e4+10,MD=1e9+7;
	struct node{
		int x,y;
	}e[N];
	bool cmp(node a,node b){
		return a.y<b.y;
	}
	bool cant[25][25],vis[25][25];
	long long ans=0;
	void dfs(int x,int y,int cnt){
		if(x>n){
			if(cnt==k)ans=(ans+1)%MD;
			return;
		}
		if(y>m){
			dfs(x+1,1,cnt);return;
		}
		if(cnt==k){
			ans=(ans+1)%MD;
			return;
		}
		if(!vis[x-1][y]&&!vis[x][y-1]&&!cant[x][y]){
			vis[x][y]=true;
			dfs(x,y+1,cnt+1);
			vis[x][y]=false;
		}
		dfs(x,y+1,cnt);
	}
	inline ll read(){ll d=0,f=0;char ch=getchar();while(ch>'9'||ch<'0'){if(ch=='-')f=1;ch=getchar();}while(ch>='0'&&ch<='9'){d=(d<<1)+(d<<3)+ch-'0';ch=getchar();}return f?-d:d;}
int main(){
	freopen("count.in","r",stdin);
	freopen("count.out","w",stdout);
	T=rd;
	while(T--){
		n=rd,m=rd,k=rd,t=rd;
		for_(i,1,t){
			int x=rd,y=rd;
			e[i].x=x,e[i].y=y;
		}
		sort(e+1,e+1+t,cmp);
		if(t==0){
			if(k==2){
				ll tot=(n*m);
				cout<<(unsigned long long)max((ll)0,(((tot*(tot-1)/2)%MD+MD-(n*(m-1)%MD))%MD+MD-(m*(n-1)%MD))%MD)<<endl;
				continue;
			}
			if(k==3){
				ll tot=n*m;
				cout<<(long long)max((ll)0,
					((((((tot*(tot-1)*(tot-2)/6)%MD+MD-((tot-2)*n*(m-1)%MD))%MD+MD-((tot-2)*m*(n-1)%MD))%MD
				+(4*(n-1)*(m-1))%MD)%MD
				+(n-2)*m%MD)%MD
				+(m-2)*n%MD)%MD)<<endl;
				continue;
			}
		}
		if(n<=20&&m<=20){
			memset(cant,0,sizeof(cant));
			memset(vis,0,sizeof(vis));
			for_(i,1,t){
				int x=e[i].x,y=e[i].y;
				cant[x][y]=true;
			}
			ans=0;
			dfs(1,1,0);
			cout<<ans<<endl;
			continue;
		}
	}
	
	
	
	
	
	
	
	return 0;
}
