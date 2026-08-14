#include <bits/stdc++.h>
#define ll long long
const int DEBUG=0;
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
	freopen("orange.in","r",stdin);
	freopen("orange.out","w",stdout);
}
const int N=2e5+100;
int a[N];
struct SEG{
	#define MID int mid=(l+r)>>1;
	#define ls(x) (x<<1)
	#define rs(x) (x<<1|1)
	int tree[N*4];
	il void push_up(int p){
		tree[p]=(tree[ls(p)]^tree[rs(p)]);
		return ;
	}
	void build(int p,int l,int r,int opt){
		if(l==r) {
			if(l%2==opt)
				tree[p]=a[l];
			return ;
		}
		MID;
		build(ls(p),l,mid,opt);
		build(rs(p),mid+1,r,opt);
		push_up(p);
		return ;
	}
	void update(int p,int l,int r,int x,int k){
		if(l==r) {
			tree[p]=k;
			return ;
		}
		MID;
		if(x<=mid) update(ls(p),l,mid,x,k);
		else update(rs(p),mid+1,r,x,k);
		push_up(p);
		return ;
	}
	int query(int p,int l,int r,int nl,int nr){
		if(nl<=l&&r<=nr) {
			return tree[p];
		}
		MID;
		int ans=0;
		if(nl<=mid) ans=(ans^query(ls(p),l,mid,nl,nr));
		if(mid<nr) ans=(ans^query(rs(p),mid+1,r,nl,nr));
		return ans;
	}
}t1,t2;
int main(){
	fil();
	int n=read(),q=read();
	for(int i=1;i<=n;i++) a[i]=read();
	t1.build(1,1,n,1);
	t2.build(1,1,n,0);
	for(int i=1;i<=q;i++) {
		int opt=read();
		if(opt==1) {
			int x=read(),k=read();
			if(x%2==0) t2.update(1,1,n,x,k);
			else t1.update(1,1,n,x,k);
		}else{
			int l=read(),r=read();
			int len=r-l+1;
			if(len%2==0) {
				puts("0");
			}else{
				if(l%2==0) {
					printf("%d\n",t2.query(1,1,n,l,r));
				}else{
					printf("%d\n",t1.query(1,1,n,l,r));
				}
			}
		}
		
	}
	return 0;
}

