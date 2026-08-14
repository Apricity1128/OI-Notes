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
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
const int mod=1e9+7;
int ksm(int a,int b) {
	a=a%mod;
	if(b==0) return 1;
	if(b==1) return a%mod;
	int s=ksm(a,b/2);
	s=s*s%mod;
	if(b%2==1) s=s*a%mod;
	return s;
}
#define sgn(x) (((x)%2==0?1:(mod-1)))
const int N=55;
int X[N],Y[N],a[N][N],f[1200];
struct node{
	int x1,y1,x2,y2,v;
}q[N];
void work() {
	int h=read(),w=read(),m=read(),n=read();
	int cnt1=0,cnt2=0;
	for(int i=1;i<=n;i++) {
		int x1=read()-1,y1=read()-1,x2=read(),y2=read(),v=read();
		X[++cnt1]=x1,X[++cnt1]=x2;
		Y[++cnt2]=y1,Y[++cnt2]=y2;
		q[i]=node{x1,y1,x2,y2,v}; 
	}
	X[++cnt1]=h,Y[++cnt2]=w;
	sort(X+1,X+1+cnt1);int tot1=unique(X+1,X+1+cnt1)-X-1;
	sort(Y+1,Y+1+cnt2);int tot2=unique(Y+1,Y+1+cnt2)-Y-1;
	for(int i=1;i<=n;i++) {
		q[i]=node{lower_bound(X+1,X+1+tot1,q[i].x1)-X,lower_bound(Y+1,Y+1+tot2,q[i].y1)-Y,lower_bound(X+1,X+1+tot1,q[i].x2)-X,lower_bound(Y+1,Y+1+tot2,q[i].y2)-Y,q[i].v};
	}
	for(int i=0;i<(1<<n);i++) {
		int ans=1;
		for(int x=1;x<=tot1;x++) {
			for(int y=1;y<=tot2;y++) a[x][y]=m;
		}
		for(int j=1;j<=n;j++) {
			for(int x=q[j].x1+1;x<=q[j].x2;x++) {
				for(int y=q[j].y1+1;y<=q[j].y2;y++) {
					a[x][y]=min(a[x][y],q[j].v);
				}
			}
		}
		for(int j=1;j<=n;j++) {
			if((i&(1<<j-1))==0) continue;
			for(int x=q[j].x1+1;x<=q[j].x2;x++) {
				for(int y=q[j].y1+1;y<=q[j].y2;y++) {
					a[x][y]=min(a[x][y],q[j].v-1);
				}
			}
		}
		for(int x=1;x<=tot1;x++) {
			for(int y=1;y<=tot2;y++) {
				int s=(X[x]-X[x-1])*(Y[y]-Y[y-1]);	
				ans=ans*ksm(a[x][y]%mod,s)%mod;	
			}
		}
		f[i]=ans%mod;
	}
	int res=0;
	for(int i=0;i<(1<<n);i++) {
		res+=f[i]*sgn(__builtin_popcount(i))%mod;
		res%=mod;
	}
	cout<<res<<endl;
}
signed main(){
//	fil();
//	freopen("a.out","w",stdout);
	int T=read(); while(T--) work();
	return 0;
}
/*
36276806
885300651


\]
1
10000 10000 1357 1
5 5 9995 9995 1111 

*/
