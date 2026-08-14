#include <bits/stdc++.h>
#define ll long long
#define db if(0)
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("similar.in","r",stdin);
	freopen("similar.out","w",stdout);
}
#define ull unsigned long long
const int N=1e5+500,v=1e5+1;
int m[N];
ull has[N];
int rt[N];
int n;
namespace seg{
	struct tree{
		int ls,rs,cnt;
		ull has1,has2;		
	}t[N*32];
	#define ls(x) (t[x].ls)
	#define rs(x) (t[x].rs)
	#define mid (l+r>>1)
	void push_up(int p) {
		t[p].cnt=t[ls(p)].cnt+t[rs(p)].cnt;
		t[p].has1=t[ls(p)].has1+t[rs(p)].has1;
	}
	int ct;
	void update(int &p,int pre,int l,int r,int x,int k) {
		p=++ct;
		t[p]=t[pre];
		if(l==r) {
			t[p].has1+=has[l];//t[p].has1*131ull+l;
			t[p].has2=t[p].has1; 
			t[p].cnt+=k;
			return ;
		}
		if(x<=mid) update(ls(p),ls(pre),l,mid,x,k);
		else update(rs(p),rs(pre),mid+1,r,x,k);
		push_up(p);
	}
	int ask(int p,int q,int l,int r,int nl,int nr){
		if(nl<=l&&r<=nr) {
			return t[q].cnt-t[p].cnt;
		}
		int ans=0;
		if(nl<=mid) ans+=ask(ls(p),ls(q),l,mid,nl,nr);
		if(mid<nr) ans+=ask(rs(p),rs(q),mid+1,r,nl,nr);
		return ans;
	}
	int query(int a,int b,int c,int d,int l,int r) {
		//a<b,c<d;
		if(l==r) {
			if(t[b].has1-t[a].has1==t[d].has1-t[c].has1) return 0;
			else return l;	
		}
		ull x=t[ls(b)].has1-t[ls(a)].has1,y=t[ls(d)].has1-t[ls(c)].has1;
		if(x==y) {
			return query(rs(a),rs(b),rs(c),rs(d),mid+1,r);
		} else{
			return query(ls(a),ls(b),ls(c),ls(d),l,mid);
		}
	}
	int query2(int a,int b,int c,int d,int l,int r) {
		//a<b,c<d;
		//right
		if(l==r) {
			if(t[a].has1-t[b].has1==t[c].has1-t[d].has1) return n+1;
			else return l;	
		}
		ull x=t[rs(a)].has1-t[rs(b)].has1,y=t[rs(c)].has1-t[rs(d)].has1;
		if(x==y) {
			return query2(ls(a),ls(b),ls(c),ls(d),l,mid);
		} else{
			return query2(rs(a),rs(b),rs(c),rs(d),mid+1,r);
		}
	}
	int query3(int a,int b,int c,int d,int l,int r,int nl,int nr) {
		if(nl>nr) return 1;
		if(nl<=l&&r<=nr) {
			return t[b].has1-t[a].has1==t[d].has1-t[c].has1;
		}
		int ans=1;
		if(nl<=mid) ans&=query3(ls(a),ls(b),ls(c),ls(d),l,mid,nl,nr);
		else ans&=query3(rs(a),rs(b),rs(c),rs(d),mid+1,r,nl,nr);
		return ans; 
	}
}
using namespace seg;
int a[N];
ll sum[N];
mt19937 mt(time(0));
int main(){
	fil();
	n=read();
	int q=read();
	for(int i=1;i<=n;i++) a[i]=read(),sum[i]=sum[i-1]+a[i];
	for(int i=1;i<=n;i++) has[i]=mt();//printf("%ull ",has[i]);
	m[0]=1;
	for(int i=1;i<=n;i++) m[i]=m[i-1]*131ull;
	for(int i=1;i<=n;i++) {
		update(rt[i],rt[i-1],1,v,a[i],1);
	}
	for(int i=1;i<=q;i++) {
		int a=read()-1,b=read(),c=read()-1,d=read();
		int l=query(rt[a],rt[b],rt[c],rt[d],1,v);
		int r=query2(rt[a],rt[b],rt[c],rt[d],1,v);
		if(l==0&&r==n+1) {
			puts("YES");
			continue;
		}
		if(sum[b]-sum[a]>sum[d]-sum[c]) swap(a,c),swap(b,d);
		cout<<l<<" "<<r<<" "<<query3(rt[a],rt[b],rt[c],rt[d],1,v,l+1,r-1)<<" "<<ask(rt[a],rt[b],1,v,1,l)<<" "<<ask(rt[c],rt[d],1,v,1,r-1)<<endl;
		if(query3(rt[a],rt[b],rt[c],rt[d],1,v,l+1,r-1)&&(((ask(rt[a],rt[b],1,v,1,l)==ask(rt[c],rt[d],1,v,1,r-1)+1)))) {
			puts("YES");
		}else{
			puts("NO");
		}
	}
	return 0;
}
