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
	freopen("array.in","r",stdin);
	freopen("array.out","w",stdout);
}
int cnt[N];
struct SEG{
	#define ls(x) (x<<1)
	#define rs(x) (x<<1|1)
	#define MID int mid=l+r>>1;
	inline void push_up(int p){
		tree[p]=min(tree[ls(p)],tree[rs(p)]);
		return ;
	}
	inline void push_down(int p) {
		tree[ls(p)]+=tag[p],tree[rs(p)]+=tag[p];
		tag[ls(p)]+=tag[p],tag[rs(p)]+=tag[p];
		tag[p]=0;
		return ;
	}
	void update(int p,int l,int r,int nl,int nr,int k){
		if(nl<=l&&r<=nr) {
			tree[p]+=k;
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
};
int main(){
	//fil();
	int n=read(),m=read();
	for(int i=1;i<=n;i++) d[i]=read();
	for(int i=1;i<=m;i++) a[i]=read();
	for(int i=1;i<=n;i++) {
		pre[i]=pos[d[i]];
		pos[d[i]]=i;
	}
	for(int i=1;i<=n;i++) {
		i
	}
		
	return 0;
}
 
