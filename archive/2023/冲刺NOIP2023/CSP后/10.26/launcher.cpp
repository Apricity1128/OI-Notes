#include <bits/stdc++.h>
#define ll long long
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(c<'0'||c>'9') tag=(c=='-'?-1:1),c=getchar();
	while(c>='0'&&c<='9') h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("launcher.in","r",stdin);
	freopen("launcher.out","w",stdout);
}
const int N=1010;
int n;
#define db double
struct node{
	db x,y;
}s[N];
int f[N],siz[N];
void init() {
	for(int i=1;i<=n;i++) f[i]=i,siz[i]=1;
}
db dis(node a,node b) {
	db dy=b.y-a.y,dx=b.x-a.x;
	return sqrt(dy*dy+dx*dx);
}
int find(int x){
	if(f[x]==x) return x;
	else return f[x]=find(f[x]);
}
void merge(int u,int v){
	int x=find(u),y=find(v);
	if(x==y) return ;
	if(siz[x]<siz[y]) swap(x,y);
	f[y]=x;
	siz[x]+=siz[y];
	return ;
}
const db eps=1e-9;
int cmp(db a,db b) {
	if(a-b<eps) return -1;
	if(b-a<eps) return 1;
	return 0;
}
bool check(db mid) {
	init();
	mid=mid*2.00;
	for(int i=1;i<=n;i++) {
		for(int j=1;j<i;j++) {
			if(i==j) continue;
			if(cmp(dis(s[i],s[j]),mid)==-1) {
				merge(i,j);
			}
		}
	}
	int cnt=0;
	for(int i=1;i<=n;i++) {
		if(f[i]==i) cnt++;
	}
	if(cnt==1) return 1;
	else return 0;
}
signed main(){
//	fil();
	n=read();
	for(int i=1;i<=n;i++) {
		int x=read(),y=read();
		s[i]=node{x,y};
	}
	db l=0,r=1e9+100,mid=0,ans=0,d=1e-7;
	while(l<=r) {
		mid=(l+r)/2.0;
		if(check(mid)) {
			r=mid-d;
			ans=mid;
		}else{
			l=mid+d;
		} 
	}
	printf("%.10lf\n",ans);
	return 0;
}

