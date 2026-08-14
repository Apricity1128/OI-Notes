#include <bits/stdc++.h>
#define ll long long
#define int ll
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
const int N=4e5+100;
int x[N],y[N];
struct SEG{
	int tmin[N*4],tsum[N*4],tag[N*4];
	#define ls(x) (x<<1)
	#define rs(x) (x<<1|1)
	void push_up(int p){
		tmin[p]=min(tmin[ls(p)],tmin[rs(p)]);
		tsum[p]=0;
		if(tmin[p]==tmin[ls(p)]) tsum[p]+=tsum[ls(p)];
		if(tmin[p]==tmin[rs(p)]) tsum[p]+=tsum[rs(p)];
		return ;
	}
	#define MID int mid=l+r>>1;
	void push_down(int p,int l,int r){
		if(tag[p]==0) return ;
		MID;
		tmin[ls(p)]+=tag[p],tmin[rs(p)]+=tag[p];
//		tsum[ls(p)]+=tag[p]*(mid-l+1),tsum[rs(p)]+=tag[p]*(r-mid);
		tag[ls(p)]+=tag[p],tag[rs(p)]+=tag[p];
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
//	int query(int p,int l,int r,int nl,int nr,int )
	void build(int p,int l,int r,int type){
		if(l==r){
			if(type==1)tsum[p]=y[l]-y[l-1];
			else tsum[p]=x[l]-x[l-1];
			tmin[p]=0;
			return ;
		}
		MID;
		build(ls(p),l,mid,type);
		build(rs(p),mid+1,r,type);
		push_up(p); 
	}
}t,t2;
struct edge{
	int x,l,r,val;
}e[N*2],e1[N*2],e2[N*2];
bool cmp(edge a,edge b){
	return a.x<b.x;
}
signed main(){
    int n=read();
 	for(int i=1;i<=n;i++) {
 		int x1=read()+N,y1=read()+N,x2=read()+N,y2=read()+N;
		if(x1>x2) swap(x1,x2);
		if(y1>y2) swap(y1,y2);
		x[i]=x1,x[n+i]=x2;
		y[i]=y1,y[n+i]=y2;
		e1[i]=edge{x1,y1,y2,1};
		e1[n+i]=edge{x2,y1,y2,-1};
		e2[i]=edge{y1,x1,x2,1};
		e2[n+i]=edge{y2,x1,x2,-1};
	}
	sort(x+1,x+1+2*n);
	sort(y+1,y+1+2*n);
	sort(e1+1,e1+1+2*n,cmp);
	sort(e2+1,e2+1+2*n,cmp);
	n=n*2;
	int tot1=unique(x+1,x+1+n)-(x+1);
	int tot2=unique(y+1,y+1+n)-(y+1);
	t.build(1,1,tot2,1);
	t2.build(1,1,tot1,0);
	int ans=0,las=0;
	for(int i=1;i<=n;i++) {
		e[i]=e1[i];
		e[i].l=lower_bound(y+1,y+1+tot2,e1[i].l)-y;
		e[i].r=lower_bound(y+1,y+1+tot2,e1[i].r)-y;
		t.update(1,1,tot2,e[i].l+1,e[i].r,e[i].val);
		int sum=y[tot2]-t.tsum[1];
//		cout<<abs(sum-las)<<endl;	
		ans+=abs(sum-las);
		las=sum;
	} 
	las=0;
	for(int i=1;i<=n;i++) {
		e[i]=e2[i];
		e[i].l=lower_bound(x+1,x+1+tot1,e2[i].l)-x;
		e[i].r=lower_bound(x+1,x+1+tot1,e2[i].r)-x;
		t2.update(1,1,tot1,e[i].l+1,e[i].r,e[i].val);
		int sum=x[tot1]-t2.tsum[1];
//		cout<<abs(sum-las)<<endl;	
		ans+=abs(sum-las);
		las=sum;
	}
	cout<<ans;
	return 0;
}

