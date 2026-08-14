#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(c<'0'||c>'9') tag=(c=='-'?-1:1),c=getchar();
	while(c>='0'&&c<='9') h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("P4097_11.in","r",stdin);
	freopen("P4097.out","w",stdout);
}
#define db double
const int N=3e5+100;
const db eps=1e-9;
int cmp(db x,db y) {
	if(x-y>eps) return 1;// x>y
	if(y-x>eps) return -1;//x<y
	return 0;
}
#define MID int mid=l+r>>1;
#define ls(x) (x<<1)
#define rs(x) (x<<1|1)
struct line{
	db k,b;
}p[N];
int cnt;
db calc(int u,int x){
	return p[u].k*x+p[u].b;
}
void add(int x0,int y0,int x1,int y1){
	cnt++;
	if(x0==x1) {
		p[cnt].k=0,p[cnt].b=max(y0,y1);
	}else{
		p[cnt].k=1.0*(y1-y0)/(x1-x0),p[cnt].b=y0-p[cnt].k*x0; 
	}
}
int s[N*4];
void update(int p,int l,int r,int u) {
	int &v=s[p];
	MID;
	int bmid=cmp(calc(u,mid),calc(v,mid));
	if(bmid==1||(bmid==0&&u<v)) swap(u,v); // u>v  
	int bl=cmp(calc(u,l),calc(v,l)),br=cmp(calc(u,r),calc(v,r));
	if(bl==1||(bl==0&&u<v)) update(ls(p),l,mid,u);
	if(br==1||(br==0&&u<v)) update(rs(p),mid+1,r,u);
	return ;
}
const int _1e9=1e9;
void modify(int p,int l,int r,int nl,int nr,int u) {
	if(nl<=l&&r<=nr) {
		update(p,l,r,u);
		return ;
	}
	MID;
	if(nl<=mid) modify(ls(p),l,mid,nl,nr,u);
	if(mid<nr) modify(rs(p),mid+1,r,nl,nr,u);
	return ;
}
#define pdi pair<double,int>
pdi pmax(pdi x,pdi y){
	if(cmp(x.first,y.first)==-1) return y;
	else if(cmp(x.first,y.first)==1) return x;
	else return x.second<y.second?x:y;
}
pdi query(int p,int l,int r,int d) {
	if(r<d||d<l) return {0,0};
	double res=calc(s[p],d);
	if(l==r) {
		return {res,s[p]};
	}
	MID;
	return pmax({res,s[p]},pmax(query(ls(p),l,mid,d),query(rs(p),mid+1,r,d))); 
}
int n;
const int mod=39989;
signed main(){
//	fil();
	n=read();
	int lastans=0;
	for(int i=1;i<=n;i++) {
		int op=read();//,lastans=0;
		if(op==0) {
			int x=read();
			x=(x+lastans-1+mod)%mod+1;
			printf("%d\n",lastans=query(1,1,mod,x).second);
		}else{
			int x0=read(),y0=read(),x1=read(),y1=read();
			x0=(x0+lastans-1)%39989+1,x1=(x1+lastans-1)%39989+1;
			y0=(y0+lastans-1)%_1e9+1,y1=(y1+lastans-1)%_1e9+1;
			if(x0>x1) swap(x0,x1),swap(y0,y1);
			
			add(x0,y0,x1,y1);
			modify(1,1,mod,x0,x1,cnt);
		}
	}	
	return 0;
}

