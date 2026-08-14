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
const int N=1e6+100,Z=1e6+10;
int n,m,a[N];
struct node{
	struct tree{
		int ls,rs,val;
	}t[N*30];
	int rt[N],cnt;
	#define ls(x) (t[x].ls)
	#define rs(x) (t[x].rs)
	#define mid (l+r>>1)
	void push_up(int p){
		t[p].val=t[ls(p)].val+t[rs(p)].val;
		return ;
	}
	int modify(int pre,int l,int r,int x,int k){
		int p=++cnt;
		t[p]=t[pre],t[p].val+=k;
		if(l==r) {
			return p;
		}
		if(x<=mid) ls(p)=modify(ls(pre),l,mid,x,k);
		else rs(p)=modify(rs(pre),mid+1,r,x,k);
		push_up(p);
		return p; 
	}
	void build() {
		rt[0]=modify(0,1,Z,0,0);
		for(int i=1;i<=n;i++) {
			rt[i]=modify(rt[i-1],1,Z,a[i],1);
		}
	}
	int query1(int p,int l,int r,int nl,int nr) {
		if(nr<=0) return 0;
		if(nl<=l&&r<=nr) return t[p].val;
		int ans=0;
		if(nl<=mid) ans+=query1(ls(p),l,mid,nl,nr);
		if(mid<nr) ans+=query1(rs(p),mid+1,r,nl,nr); 
		return ans;
	}
	int q2(int l,int r,int k) {
		k--;
		return r-l+1-(query1(rt[r],1,Z,1,k)-query1(rt[l-1],1,Z,1,k));
	}
	int query2(int l,int r,int k){
		return r-l+1-query1(rt[l-1],rt[r],1,Z,k);
	}
	int q3(int l,int r,int x,int y){
		return r-l+1-(query1(rt[r],1,Z,1,x-1)-query1(rt[l-1],1,Z,1,x-1))-q2(l,r,y+1);
	}
	int query3(int l,int r,int x,int y) {
		return r-l+1-query1(rt[l-1],rt[r],1,Z,x-1)-query2(rt[l-1],rt[r],y+1);
	}
}t;
int main(){
	n=read(),m=read();
	for(int i=1;i<=n;i++) a[i]=read();
	t.build();
	for(int i=1;i<=m;i++) {
		int l=read(),r=read(),x=read(),y=read();
		printf("%d\n",t.q3(l,r,x,y));
	} 
	return 0;
}
