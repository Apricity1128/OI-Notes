#include <bits/stdc++.h>
#define int long long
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
const int N=2e5+500;
struct tree{
	int ls,rs,v;
}t[N*40];
#define ls(x) (t[x].ls)
#define rs(x) (t[x].rs)
#define mid (l+r>>1)
inline void push_up(int p) {
	t[p].v=t[ls(p)].v+t[rs(p)].v;
}
int merge(int p,int q,int l,int r) {
	if(!p||!q) return p+q;
	if(l==r) return t[p].v+=t[q].v,p;
	ls(p)=merge(ls(p),ls(q),l,mid);rs(p)=merge(rs(p),rs(q),mid+1,r);
	push_up(p);return p;
}
int cnt;
void split(int x,int &y,int k) {
	if(!x) return y=0,void();
	y=++cnt;
	int p=t[ls(x)].v;
	if(k>p) split(rs(x),rs(y),k-p);
	else swap(rs(x),rs(y));
	if(k<p) split(ls(x),ls(y),k);
	t[y].v=t[x].v-k;
	t[x].v=k;
	return ;
}
void split(int x,int &y,int l,int r,int k) {
	if(!x||k==r) return y=0,void();
	y=++cnt;
	if(k<=mid) swap(rs(x),rs(y)),split(ls(x),ls(y),l,mid,k);
	else {
		split(rs(x),rs(y),mid+1,r,k);
	}
	push_up(x),push_up(y);
}
void update(int &p,int l,int r,int x,int k) {
	if(!p) p=++cnt;
	if(l==r) return t[p].v+=k,void();
	if(x<=mid) update(ls(p),l,mid,x,k);
	else update(rs(p),mid+1,r,x,k);
	push_up(p);
	return ;
}
int query(int p,int l,int r,int nl,int nr) {
	if(nl<=l&&r<=nr) {
		return t[p].v;
	}
	int ans=0;
	if(nl<=mid) ans+=query(ls(p),l,mid,nl,nr);
	if(mid<nr) ans+=query(rs(p),mid+1,r,nl,nr);
	return ans;
}
int ask(int p,int l,int r,int kth) {
	if(l==r) {
		return l;
	}
	int c=t[ls(p)].v;
	if(c<kth) return ask(rs(p),mid+1,r,kth-c);
	else return ask(ls(p),l,mid,kth);
}
int rt[N];
signed main(){
//	fil();
	int n=read(),m=read();
	int id=1;
	int tmp=m+1;
	for(int i=1;i<=n;i++) update(rt[id],1,n,i,read());
	while(m--) {
		int op=read(),p=read();
		if(op==0) {
			int x=read(),y=read();
			id++;
			split(rt[p],rt[id],1,n,x-1);
			split(rt[id],rt[tmp],1,n,y);
//			cout<<"split:siz---"<<t[rt[id]].v<<endl;
			rt[p]=merge(rt[p],rt[tmp],1,n);
		}
		if(op==1) {
			int t=read();
			merge(rt[p],rt[t],1,n);
		}
		if(op==2) {
			int x=read(),q=read();
			update(rt[p],1,n,q,x);
		}
		if(op==3) {
			int x=read(),y=read();
			printf("%lld\n",query(rt[p],1,n,x,y));
		} 
		if(op==4) {
			int k=read();
			if(t[rt[p]].v<k) puts("-1");
			else printf("%lld\n",ask(rt[p],1,n,k));
		}
	}
	return 0;
}

