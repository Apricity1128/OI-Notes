#include <bits/stdc++.h>
#define int long long
#define db if(0)
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("array.in","r",stdin);
	freopen("array.out","w",stdout);
}
struct vec{
	int x,y;
		vec operator - (vec b) {
		return vec{b.x-x,b.y-y};
	}
	int operator * (vec b) {
		return x*b.y-y*b.x;
	}
};
void checkmin(vec &a,vec b) {
	if(a.x*a.y>b.x*b.y) {
		a=b;
	}
	else if((a.x*a.y==b.x*b.y)&&a.x>b.x) {
		a=b;
	}
	return ;
}
const int M=1e4+55;
struct node{
	int u,v,a,b,w;
	bool operator < (node b) const{
		return w<b.w;
	}
}e[M];
const int N=225;
int f[N],siz[N];
int n,m;
void init() {
	for(int i=1;i<=n;i++) f[i]=i,siz[i]=1;
}
int find(int x) {
	if(f[x]==x) return x;return f[x]=find(f[x]);
}
bool merge(int x,int y) {
	int u=find(x),v=find(y);
	if(u==v) return false;
	if(siz[u]<siz[v]) swap(u,v);
	siz[u]+=siz[v];f[v]=u;
	return true;
}
vec ans={1000000000,1000000000};
vec kru() {
	vec res={0,0};
	sort(e+1,e+1+m);init();
	int cnt=0;
	for(int i=1;i<=m;i++) {
		int u=e[i].u,v=e[i].v;
		if(!merge(u,v)) continue;
		cnt++;
		res.x+=e[i].a,res.y+=e[i].b;
	}
	return res;
}
void solve(vec v1,vec v2) {
	for(int i=1;i<=m;i++) {
		e[i].w=(v1.y-v2.y)*e[i].a-(v1.x-v2.x)*e[i].b;
	}
	vec v3;
	checkmin(ans,v3=kru());
	if((v2-v1)*(v3-v1)>=0) return ;
	solve(v1,v3);solve(v3,v2); 
}
signed main(){
	//fil();
	n=read(),m=read();
	for(int i=1;i<=m;i++) {
		int u=read()+1,v=read()+1,a=read(),b=read();
		e[i]=node{u,v,a,b,0};
	}
	for(int i=1;i<=m;i++) e[i].w=e[i].a;
	vec v1,v2;
	checkmin(ans,v1=kru());
//	cout<<v1.x<<endl;
	for(int i=1;i<=m;i++) e[i].w=e[i].b;
	checkmin(ans,v2=kru());
//	cout<<v2.x<<endl;
	solve(v1,v2);
	printf("%lld %lld",ans.x,ans.y);
	return 0;
}

