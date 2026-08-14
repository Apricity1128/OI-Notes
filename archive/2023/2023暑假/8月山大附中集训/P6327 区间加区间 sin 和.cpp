#include <bits/stdc++.h>
using namespace std;
#define ll long long
/*
sin(a+b)=sin(a)cos(b)+sin(b)cos(a)
cos(a+b)=cos(a)cos(b)-sin(a)sin(b)
*/
const int N=2e5+100;
int a[N];
int read(){
	int h=0,tag=1;char c=getchar();
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
struct SEG{	
	#define db double
	db tsin[N*4],tag[N*4],tcos[N*4];
	#define MID int mid=l+r>>1;
	#define ls(x) (x<<1)
	#define rs(x) (x<<1|1)
	void push_up(int p){
		tsin[p]=tsin[ls(p)]+tsin[rs(p)];
		tcos[p]=tcos[ls(p)]+tcos[rs(p)];
		return ;
	}
	void push_down(int p,int l,int r){
		if(tag[p]==0) return ;
		db t1=tsin[ls(p)]*cos(tag[p])+sin(tag[p])*tcos[ls(p)];
		db t2=tsin[rs(p)]*cos(tag[p])+sin(tag[p])*tcos[rs(p)];
		tcos[ls(p)]=cos(tag[p])*tcos[ls(p)]-sin(tag[p])*tsin[ls(p)];
		tcos[rs(p)]=cos(tag[p])*tcos[rs(p)]-sin(tag[p])*tsin[rs(p)];
		tsin[ls(p)]=t1,tsin[rs(p)]=t2;	
		tag[ls(p)]+=tag[p],tag[rs(p)]+=tag[p];

		tag[p]=0;
		return ;
	}
	void build(int p,int l,int r){
		if(l==r) {
			tsin[p]=sin(a[l]);
			tcos[p]=cos(a[l]);
			return ;
		}
		MID;
		build(ls(p),l,mid);
		build(rs(p),mid+1,r);
		push_up(p);
		return ;
	}
	db query(int p,int l,int r,int nl,int nr){
		if(nl<=l&&r<=nr){
			return tsin[p];
		}
		MID;
		push_down(p,l,r);
		db ans=0;
		if(nl<=mid) ans+=query(ls(p),l,mid,nl,nr);
		if(mid<nr) ans+=query(rs(p),mid+1,r,nl,nr);
		return ans;
	}
	void update(int p,int l,int r,int nl,int nr,db k){
		if(nl<=l&&r<=nr){
			double t1=tsin[p]*cos(k)+tcos[p]*sin(k);
			tcos[p]=tcos[p]*cos(k)-tsin[p]*sin(k);
			tsin[p]=t1;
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
}t;
int n,m;
int main(){
	n=read();
	for(int i=1;i<=n;i++) a[i]=read();
	m=read();
	t.build(1,1,n);
	for(int i=1;i<=m;i++){
		int opt=read(),l=read(),r=read();
		if(opt==1) {
			int v=read();
			t.update(1,1,n,l,r,v);
		}else {
			printf("%.1lf\n",t.query(1,1,n,l,r));
		}
	}
	return 0;
}
