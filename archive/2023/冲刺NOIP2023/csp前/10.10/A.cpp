#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
#define ls(x) (x<<1)
#define rs(x) (x<<1|1)
#define MID int mid=(l+r)>>1
const int N=2e5+500;
int tmin[N*4],tcnt[N*4],tag[N*4];
void push_up(int p) {
	tmin[p]=min(tmin[ls(p)],tmin[rs(p)]);
	tcnt[p]=0;
	if(tmin[p]==tmin[ls(p)]) tcnt[p]+=tcnt[ls(p)];
	if(tmin[p]==tmin[rs(p)]) tcnt[p]+=tcnt[rs(p)];
	return ;
}
void build(int p,int l,int r){
	if(l==r) {
		tcnt[p]=1;
		return ;
	}
	MID;
	build(ls(p),l,mid);
	build(rs(p),mid+1,r);
	push_up(p);
	return ;
}
void push_down(int p,int l,int r){
	MID;
	tmin[ls(p)]+=tag[p],tmin[rs(p)]+=tag[p];
	tag[rs(p)]+=tag[p],tag[ls(p)]+=tag[p];
	tag[p]=0;
	return ;
}
void update(int p,int l,int r,int nl,int nr,int k){
	if(nl<=l&&r<=nr) {
		tmin[p]+=k;
		tag[p]+=k;
		return ;
	}
	MID;
	push_down(p,l,r);
	if(nl<=mid) update(ls(p),l,mid,nl,nr,k);
	if(mid<nr) update(rs(p),mid+1,r,nl,nr,k);
	push_up(p);
	return ;
}
struct edge{
	int x,l,r,k;
}e[N];
bool cmp(edge a,edge b){
	return a.x<b.x;
}
int main(){
	freopen("square.in","r",stdin);
	freopen("square.out","w",stdout);
	int n=read();
	int sn=2600,cnt=0,tag=0;
	for(int i=1;i<=n;i++) {
		char c;
		scanf("%c",&c);
		int x=read(),y=read(),d=read();
		if(c=='A') {
			tag=1;
			e[++cnt]=edge{sn+x-d/2,sn+y-d/2,sn+y+d/2,1};
			e[++cnt]=edge{sn+x+d/2,sn+y-d/2,sn+y+d/2,-1};			
		}else{
			tag=2;			 
			int X1=x-d/2,X2=x+d/2,Y1=y-d/2,Y2=y+d/2;
			e[++cnt]=edge{sn+x+y-d/2,sn+y-x-d/2,sn+y-x+d/2,1};
			e[++cnt]=edge{sn+x+y+d/2,sn+y-x-d/2,sn+y-x+d/2,-1};	
		}
	}
	sort(e+1,e+1+cnt,cmp);
	int ans=0;
	build(1,1,sn*3);
	for(int i=1;i<=cnt;i++) {
		if(e[i].x!=e[i-1].x) {
			ans+=(e[i].x-e[i-1].x)*(sn*3-tcnt[1]);
		}
		update(1,1,sn*3,e[i].l+1,e[i].r,e[i].k);
	}
	if(tag==1)
	printf("%.2lf",ans/1.0);
	if(tag==2)
	printf("%.2lf",ans/2.0);
	return 0;
}

