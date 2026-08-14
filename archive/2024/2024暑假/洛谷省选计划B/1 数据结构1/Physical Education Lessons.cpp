#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
const int N=5e5+500;
struct seg{
	struct tree{
		int ls,rs,val,tag;
		tree() {
			tag=-1;
		}
	}t[N*32];
	#define ls(x) (t[x].ls)
	#define rs(x) (t[x].rs)
	#define mid (l+r>>1)
	inline void push_up(int p) {
		t[p].val=t[ls(p)].val+t[rs(p)].val;
	}
	int cnt;
	inline void push_down(int p,int l,int r) {
		if(t[p].tag==-1) {
			return ;
		}
		if(!ls(p)) ls(p)=++cnt;
		if(!rs(p)) rs(p)=++cnt;
		t[ls(p)].tag=t[p].tag,t[rs(p)].tag=t[p].tag;
		if(t[p].tag==0) t[ls(p)].val=t[rs(p)].val=0;
		else t[ls(p)].val=mid-l+1,t[rs(p)].val=r-mid;
		t[p].tag=-1;
		return ;
	}
	void update(int &p,int l,int r,int nl,int nr,int k) {
		if(!p) p=++cnt;
		if(nl<=l&r<=nr) {
			if(k==0) t[p].val=0,t[p].tag=0;
			else t[p].val=r-l+1,t[p].tag=1;
			return ;
		}
		push_down(p,l,r);
		if(nl<=mid) update(ls(p),l,mid,nl,nr,k);
		if(mid<nr) update(rs(p),mid+1,r,nl,nr,k);
		push_up(p);
	}
}t; 
int rt;
int main(){
	//fil();
	int n=read(),q=read();
	t.update(rt,1,n,1,n,1);
	for(int i=1;i<=q;i++) {
		int l=read(),r=read(),k=read()-1;
		t.update(rt,1,n,l,r,k);
		printf("%d\n",t.t[1].val);
	}
	return 0;
}

