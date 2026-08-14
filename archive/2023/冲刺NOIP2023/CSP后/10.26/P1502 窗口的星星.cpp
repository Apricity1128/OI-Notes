#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(c<'0'||c>'9') tag=(c=='-'?-1:1),c=getchar();
	while(c>='0'&&c<='9') h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("x.in","r",stdin);
	freopen("x.out","w",stdout);
}
struct star{
	int x,y,val;
}s[N]; 
struct SEG{
	int tree[N*4],tag[N*4];
	#define ls(p) (p<<1)
	#define rs(p) (p<<1|1)
	#define mid (l+r>>1)
	void push_down(int p,int l,int r){
		tree[ls(p)]+=tag[p];
		tree[rs(p)]+=tag[p];
		tag[ls(p)]+=tag[p],tag[rs(p)]+=tag[p];
		tag[p]=0;
	}
	void push_up(int p){
		tree[p]=tree[ls(p)]+tree[rs(p)];
		return ;
	}	
	void update(int p,int l,int r,int nl,int nr,int k){
		if(nl<=l&&r<=nr) {
			tree[p]+=k;
			tag[p]+=k;
			return ;
		}
		push_down(p,l,r);
		if(nl<=mid) update(ls(p),l,mid,nl,nr,k);
		if(mid<nr) update(rs(p),mid+1,r,nl,nr,k);
		push_up(p);
		return ;
	}
};
bool cmp(node a,node b) {
	if(a.x==b.x) return a.y<b.y;
	return a.x<b.x;
}
int main(){
	//fil();
	int T=read();
while(T--) {
	int n=read(),w=read()-2,h=read()-2;
	for(int i=1;i<=n;i++) {
		s[i].x=read(),s[i].y=read(),s[i].val=read();
	}
	sort(s+1,s+1+n,cmp);
	for(int i=1;i<=n;i++) {
		
	}
} 
	return 0;
}

