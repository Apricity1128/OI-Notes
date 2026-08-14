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
	freopen("wall.in","r",stdin);
	freopen("wall.out","w",stdout);
}
const int N=2e6+100;
struct SEG{
	int tree[N*4];
	int tagmax[N*4],tagmin[N*4];
	#define MID int mid=(l+r>>1);
	#define ls(x) (x<<1)
	#define rs(x) (x<<1|1)
	void push_down(int p) {
			tree[ls(p)]=max(tree[ls(p)],tagmax[p]);
			tree[rs(p)]=max(tree[rs(p)],tagmax[p]);
			tagmax[ls(p)]=max(tagmax[p],tagmax[ls(p)]);
			tagmax[rs(p)]=max(tagmax[p],tagmax[rs(p)]);
			tagmin[rs(p)]=max(tagmax[p],tagmin[rs(p)]);
			tagmin[ls(p)]=max(tagmax[p],tagmin[ls(p)]);
			tree[ls(p)]=min(tree[ls(p)],tagmin[p]);
			tree[rs(p)]=min(tree[rs(p)],tagmin[p]);
			tagmin[ls(p)]=min(tagmin[p],tagmin[ls(p)]);
			tagmin[rs(p)]=min(tagmin[p],tagmin[rs(p)]);
			tagmax[ls(p)]=min(tagmin[p],tagmax[ls(p)]);
			tagmax[rs(p)]=min(tagmin[p],tagmax[rs(p)]);
			tagmin[p]=0x3f3f3f3f;tagmax[p]=0;

			return ;
	}
	void update1(int p,int l,int r,int nl,int nr,int k) { //max
		if(nl<=l&&r<=nr) {
			tagmax[p]=max(tagmax[p],k);
			tagmin[p]=max(tagmin[p],k);
			tree[p]=max(tree[p],k);
			return ;
		}
		push_down(p);
		MID;
		if(nl<=mid) update1(ls(p),l,mid,nl,nr,k);
		if(mid<nr) update1(rs(p),mid+1,r,nl,nr,k);
		return ;
	}
	void update2(int p,int l,int r,int nl,int nr,int k) { //min
		if(nl<=l&&r<=nr) {
			tagmin[p]=min(tagmin[p],k);
			tagmax[p]=min(tagmax[p],k);
			tree[p]=min(tree[p],k);
			return ;
		}
		push_down(p);
		MID;
		if(nl<=mid) update2(ls(p),l,mid,nl,nr,k);
		if(mid<nr) update2(rs(p),mid+1,r,nl,nr,k);
		return ;
	}
	void query(int p,int l,int r) {
		if(l==r) {
			printf("%d\n",tree[p]);
			return ;
		}
		push_down(p);
		MID;
		query(ls(p),l,mid);
		query(rs(p),mid+1,r);
		return ;
	}
}t;
int n,k;
int main(){
//	fil();
	int n=read(),m=read();
	memset(t.tagmax,0,sizeof t.tagmax);
	memset(t.tagmin,0x3f,sizeof t.tagmin);
	for(int i=1;i<=m;i++) {
		int op=read(),l=read()+1,r=read()+1,k=read();
		if(op==1) t.update1(1,1,n,l,r,k);
		if(op==2) t.update2(1,1,n,l,r,k);
	}
	t.query(1,1,n);
	return 0;
}

