#include <bits/stdc++.h>
#define ll long long
const int DEBUG=1;
#define debug if(DEBUG==1)
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("protect.in","r",stdin);
	freopen("protect.out","w",stdout);
}
const int N=3050;
int a[N],sum[N];
int dp[N][N];
struct point{
	int x,y;
	point(){
		
	}
	point(int _x,int _y) { x=_x,y=_y;}
	point operator - (point b){
		return point(x-b.x,y-b.y);
	} 
	ll operator * (point b){
		return 1ll*x*b.y-1ll*y*b.x;
	} 
};
struct Hull{
	point q[N];
	int dot(point a,point b) {
		return a.x*b.x+a.y*b.y;
	}
	int tl=0;
	void init(){
		tl=0;
	}
	void insert(point x) {
		while(tl>1&&(x-q[tl])*(q[tl]-q[tl-1])>=0) --tl;
		q[++tl]=x;
	}
	int query(point x) {
		while(tl>1&&dot(x,q[tl])>=dot(x,q[tl-1])) --tl;
		return dot(x,q[tl]);
	}	
}c[N];
int main(){
//	fil();
	int t=read();
while(t--) {
	int n=read(),m=read();
	for(int i=1;i<=n;i++) a[i]=read(),sum[i]=sum[i-1]+a[i];
	sort(a+1,a+1+n,greater<int>() );
	memset(dp,0x3f,sizeof dp);
	dp[0][0]=0;
	int ans=0x3f3f3f3f;
	for(int i=0;i<m;i++) c[i].init();
	for(int j=1;j<=m;j++) {
		for(int i=j+1;i<=n;i++) {
			int f=c[j-1].query(point(-a[i],1))+a[i]*i;
			if(j<m) c[j].insert(point(i,f));
			else ans=min(ans,f);	
		}
	}
	printf("%lld\n",ans);
}
	
	return 0;
}

