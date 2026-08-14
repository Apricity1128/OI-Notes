#include <bits/stdc++.h>
#define ll long long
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
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
int dj1,dj2;int n;
const int N=110;
int a[N][N];
int ans,lie[N];
namespace sub1{
	void dfs0(int x) {
		if(x>n) {
//			if(dj1&&dj2) {
				ans++;
//			}
			return ;
		}
		for(int i=1;i<=n;i++) {
			if(a[x][i]==0||lie[i]) continue;
			lie[i]=1;dj1+=(i==x),dj2+=((i+x-1)==n);
			dfs0(x+1);
			lie[i]=0,dj1-=(i==x),dj2-=((i+x-1)==n); 
		}
	} 
}
namespace sub2 {
	
}
void work() {
	n=read();int m=read();
	ans=0;dj1=dj2=0;
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=n;j++) a[i][j]=1;
		lie[i]=0;
	}
	for(int i=1;i<=m;i++) {
		int x=read(),y=read();a[x][y]=0;
	}
	if(n<=10) {
		sub1::dfs0(1),void();
		cout<<ans<<endl;return ;
	} 
	if(m==0) {
		
	}
}
int main(){
//	fil();
	int T=read();
	while(T--) {
		work();
	}
	return 0;
}

