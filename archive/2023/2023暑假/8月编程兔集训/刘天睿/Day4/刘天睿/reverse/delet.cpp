#include <bits/stdc++.h>
using namespace std;
const int N=5e5+100;
int a[N];
struct SEG{
	int tree[N*4],tag[N*4],tmax[N*4];
	#define MID int mid=l+r>>1;
	inline void push_down(int p,int l,int r){
		if(tag[p]==-1) return ;
		MID;
		tree[p<<1]=tag[p]*(mid-l+1),tree[p<<1|1]=tag[p]*(r-mid);
		tag[p<<1]=tag[p],tag[p<<1|1]=tag[p];
		tmax[p<<1]=tag[p],tmax[p<<1|1]=tag[p];
		tag[p]=-1;
		return ;
	}
	inline void push_up(int p){
		tree[p]=tree[p<<1]+tree[p<<1|1];
		tmax[p]=max(tmax[p<<1],tmax[p<<1|1]);
		return ;
	}
	void update(int p,int l,int r,int nl,int nr,int k){
		if(nl<=l&&r<=nr) {
			tree[p]=k*(r-l+1);
			tmax[p]=k;
			tag[p]=k;
			return ;
		}
		push_down(p,l,r);
		MID;
		if(nl<=mid) update(p<<1,l,mid,nl,nr,k);
		if(mid<nr) update(p<<1|1,mid+1,r,nl,nr,k);
		push_up(p);
		return ;
	}
	int find_kth(int p,int l,int r,int k){
		if(l==r){
			return l;
		}	
		push_down(p,l,r);
		int x=tree[p<<1];
		MID;
		if(k<=x) {
			return find_kth(p<<1,l,mid,k);
		}else{
			return find_kth(p<<1|1,mid+1,r,k-x);
		}
	}
	int query(int p,int l,int r,int nl,int nr){
		if(nl<=l&&r<=nr) {
			return tmax[p];
		}
		push_down(p,l,r);
		MID;
		int ans=-1;
		if(nl<=mid) ans=max(ans,query(p<<1,l,mid,nl,nr));
		if(mid<nr) ans=max(ans,query(p<<1|1,mid+1,r,nl,nr));
		return ans;
	}
}t1,t2;
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+c-'0',c=getchar();
	return h;
}
int main(){
	freopen("delet.in","r",stdin);
	freopen("delet2.out","w",stdout);
	int n=read(),m=read();
	memset(t1.tag,-1,sizeof t1.tag);
	for(int i=1;i<=n;i++) {
		a[i]=read();
		t1.update(1,1,n,i,i,1);
		t2.update(1,1,n,i,i,a[i]);
	}
	for(int i=1;i<=m;i++) {
		int l=read(),r=read();
		int x=t1.find_kth(1,1,n,l),y=t1.find_kth(1,1,n,r);
		int ans=t2.query(1,1,n,x,y);
//		cout<<x<<" "<<y<<" "<<t1.tree[1]<<"\n";
		if(y>x) t1.update(1,1,n,x,y-1,0);
		t2.update(1,1,n,x,y-1,0);
		t2.update(1,1,n,y,y,ans);		
	}
	for(int i=1;i<=t1.tree[1];i++) {
		int x=t1.find_kth(1,1,n,i);
		printf("%d ",t2.query(1,1,n,x,x));
	}
//	for()
	return 0;
}
