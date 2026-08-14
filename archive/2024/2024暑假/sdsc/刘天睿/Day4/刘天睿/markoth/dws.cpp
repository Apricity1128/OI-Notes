#include<bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("tree.in","r",stdin);
	freopen("tree.out","w",stdout);
}
struct node{
	int x,y,m,p,r;
};
struct seg{
	struct tree{
		int ls,rs,val;
		
	};
	#define ls(x) (t[x].ls)
	#define rs(x) (t[x].rs)
	#define mid (l+r>>1)
	void push_up(int p) {
		t[p].val=max(t[ls(p)].val,t[rs(p)].val);
	}
	void update(int pre,int &p,int l,int r,int x,int k) {
		p=++cnt;
		t[p]=t[pre];t[p].val+=k;
		if(l==r) {
			return ;
		}
		if(x<=mid) update(ls(pre),ls(p),l,mid,x,k);
		else update(rs(pre),rs(p),mid+1,r,x,k);
		push_up(p);
	}
	int query(int p,int l,int r,int k) {
		if(t[rs(p)].val<=k) 
	} 
};
int main() {
//	fil();
	x0=read(),y0=read();
	p0=read(),r0=read(),n=read();
	for(int i=1;i<=n;i++) {
		int x=read(),y=read(),m=read(),p=read(),r=read();
		int dis=(x-x0)*(x-x0)+(y-y0)*(y-y0);
		update()
	}
	return 0;
}

