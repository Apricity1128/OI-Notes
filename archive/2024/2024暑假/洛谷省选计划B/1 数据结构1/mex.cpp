#include <bits/stdc++.h>
#define ll long long
#define db if(0)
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
const int N=2e5+505;
struct tree{
	int v,ls,rs;
}t[N*32];
#define ls(x) (t[x].ls)
#define rs(x) (t[x].rs)
#define mid (l+r>>1)
void push_up(int p){
	t[p].v=min(t[ls(p)].v,t[rs(p)].v);
}
int cnt;
void update(int pre,int &p,int l,int r,int x,int k) {
	 p=++cnt;
	t[p]=t[pre];
	if(l==r) {
		t[p].v=k;
		return ;
	}
	if(x<=mid) update(ls(pre),ls(p),l,mid,x,k);
	else update(rs(pre),rs(p),mid+1,r,x,k);
	push_up(p);
}
int query(int p,int l,int r,int nl,int nr,int k) {
	if(l==r) {
		return l;
	}
	if(t[ls(p)].v<k) {
		return query(ls(p),l,mid,nl,nr,k);
	}

	if(t[rs(p)].v<k) return query(rs(p),mid+1,r,nl,nr,k);
	
	return -1;
}
int a[N],rt[N];
int main(){
	//fil();
	int n=read(),m=read();
	int maxx=0;
	for(int i=1,x;i<=n;i++)  a[i]=read(),maxx=max(maxx,a[i]);
	for(int i=1;i<=n;i++) update(rt[i-1],rt[i],0,maxx,a[i],i);
	for(int i=1;i<=m;i++) {
		int l=read(),r=read();
		int ans=query(rt[r],0,maxx,0,maxx,l);
		if(ans==-1) ans=maxx+1;
		printf("%d\n",ans);
	}
	return 0;
}
