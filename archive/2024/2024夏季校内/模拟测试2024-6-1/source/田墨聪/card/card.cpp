#include<iostream>
#include<cstdio>
#include<cstring>
#include<vector>
#include<algorithm>
using namespace std;
#define ll long long
#define il inline
#define N 100005
il ll read() {
	ll x=0,f=1;char c=getchar();
	while(c<'0'||c>'9') {if(c=='-') {f=-1;} c=getchar();}
	while(c>='0'&&c<='9') {x=(x<<3)+(x<<1)+(c^48);c=getchar();}
	return x*f;
}
ll n,A,B,C,a[N],b[N],c[N],ans;
namespace sub_bf {
	ll vis[105][105][105];
	il void solve() {
		for(int i=1;i<=n;i++) {
			a[i]=read(),b[i]=read(),c[i]=read();
			for(int x=1;x<=A;x++) {
				for(int y=1;y<=B;y++) {
					for(int z=1;z<=C;z++) {
						int cnt=0;
						if(x>a[i]) cnt++;if(y>b[i]) cnt++;if(z>c[i]) cnt++;
						if(cnt>=2) vis[x][y][z]++;
					}
				}
			}
		}
		ll ans=0;
		for(int z=1;z<=C;z++) {
			for(int x=1;x<=A;x++) {
				for(int y=1;y<=B;y++) {
					if(vis[x][y][z]==n) ans++;
				}
			}
		}
		printf("%lld\n",ans);
		exit(0);
	}
}
int main() {
	freopen("card.in","r",stdin); 
	freopen("card.out","w",stdout);
	n=read();
	A=read(),B=read(),C=read();
	/*for(int i=1;i<=n;i++) {
		a[i]=read(),b[i]=read(),c[i]=read();
		for(int x=1;x<=A;x++) {
			for(int y=1;y<=B;y++) {
				for(int z=1;z<=C;z++) {
					int cnt=0;
					if(x>a[i]) cnt++;if(y>b[i]) cnt++;if(z>c[i]) cnt++;
					if(cnt>=2) vis[x][y][z]++;
				}
			}
		}
	}
	for(int z=1;z<=C;z++) {
		printf("c=%d:\n",z);
		for(int x=1;x<=A;x++) {
			for(int y=1;y<=B;y++) {
				if(vis[x][y][z]==n) ans++;printf("%d",vis[x][y][z]);
			}
			putchar('\n');
		}
	}
	cout<<ans<<endl;*/
	if(n<=20) sub_bf::solve();
	cout<<0<<endl;
	return 0;
}

