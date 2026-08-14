#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
void fil() {
	freopen("opt.in","r",stdin);
	freopen("opt.out","w",stdout);
}
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
int n,k;
const int N=1e5+5;
int a[N],b[N];

namespace sub1{
	const int M=1100;
	int mp[M][M];
	int res=1e5;
	int tag;
	pii p[122];
	void dfs(int x,int y,int sum) {
//		cout<<x<<" "<<y<<" "<<sum<<endl; 
		if(sum>n) return ;
		if(tag) return ;
		if(mp[x][y]<=sum) {
			return ;
		}
		mp[x][y]=sum;
		if(x==0) {
			res=min(res,sum);
			if(sum<=n) {
				cout<<sum<<endl;
				for(int i=1;i<=sum;i++) {
					cout<<p[i].fi<<" "<<p[i].se<<"\n";
				}
				tag=1;
			} 
			return ;
		}
		for(int i=1;i<=n;i++) {
			for(int j=1;j<=n;j++) {
				int px=x,py=y;
//				cout<<px<<" "<<py<<" "<<i<<" "<<j<<" ";
				for(int t=1;t<=k;t++) {
					int nx=(i+t-2)%n+1;
					int ny=(j+t-2)%n+1;
					int tx=x,ty=y;
					if((tx>>nx-1)&1) x-=(1<<nx-1),y+=(1<<ny-1);
					if((ty>>ny-1)&1) y-=(1<<ny-1),x+=(1<<nx-1);
				}	
//				cout<<x<<" "<<y<<endl;	
				p[sum+1]=pii(i,j);
			if(sum<=n)	dfs(x,y,sum+1);
				x=px,y=py;	
			}
		}
	}
	void work() {
		memset(mp,0x3f,sizeof mp);
		int x=0,y=0;
		for(int i=1;i<=n;i++) {
			if(a[i]) x+=(1<<i-1);
			if(b[i]) y+=(1<<i-1);
		}
		dfs(x,y,0);
//		cout<<res<<endl;
	}
};
char c[N];
int main() {
	fil();
	n=read(),k=read();
	scanf("%s",c+1);
	for(int i=1;i<=n;i++) {
		a[i]=c[i]-'0';
	}
	scanf("%s",c+1);
	for(int i=1;i<=n;i++) {
		b[i]=c[i]-'0';
	}
	if(n<=10) sub1::work();
	for(int i=1;i<=n;i++) {
		
	}
	return 0;
}

