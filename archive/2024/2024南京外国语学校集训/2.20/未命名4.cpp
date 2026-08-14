#include <bits/stdc++.h>
#define ll long long
#define db if(0)
#define il inline
const int SIZE=1<<16;
char getc(){
    static char buf[SIZE],*begin=buf,*end=buf;
    if(begin==end){
        begin=buf;
        end=buf+fread(buf,1,SIZE,stdin);   
    }
    return *begin++;  
}
#define getchar getc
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
const int N=1e5+15;
int m[N];
namespace seg{
	struct tree{
		int ls,rs,cnt;
	}t[N*60];
	#define ls(x) (t[x].ls)
	#define rs(x) (t[x].rs)
	#define mid (l+r>>1)
	inline void push_up(int p) {
		t[p].cnt=t[ls(p)].cnt+t[rs(p)].cnt;
	}
	int ct;
	void update(int &p,int pre,int l,int r,int x,int k) {
		p=++ct;
		t[p]=t[pre];
		if(l==r) {
			t[p].cnt+=k;
			return ;
		}
		if(x<=mid) update(ls(p),ls(pre),l,mid,x,k);
		else update(rs(p),rs(pre),mid+1,r,x,k);
		push_up(p);
	}
	int query(int p,int q,int l,int r,int nl,int nr) {
		if(nl<=l&&r<=nr) {
			return t[q].cnt-t[p].cnt;
		}
		int ans=0;
		if(nl<=mid) ans+=query(ls(p),ls(q),l,mid,nl,nr);
		if(mid<nr) ans+=query(rs(p),rs(q),mid+1,r,nl,nr);
		return ans;
	}

}
int a[N],rt[N];
ll sum[N];
int n,q;
namespace sub1{
	const int v=1e5+1;
	bitset<v>bt[1050],t;
	void work() {
		for(int i=1;i<=n;i++) a[i]=read(),bt[i][a[i]]=(1),bt[i]^=bt[i-1],sum[i]=sum[i-1]+a[i];
		for(int i=1;i<=n;i++) {
			seg::update(rt[i],rt[i-1],1,v,a[i],1);
		}
		for(int i=1;i<=q;i++) {
			int a=read(),b=read(),c=read(),d=read();
			t=bt[b]^bt[a-1]^bt[c-1]^bt[d];
			int x1=t._Find_first();
			if(x1==t.size()) {
				if(sum[b]-sum[a-1]==sum[d]-sum[c-1]) {
					puts("YES");
				}else{
					puts("NO");
				}
			}else{
				int x2=t._Find_next(x1);
				if(t._Find_next(x2)!=t.size()) {
					puts("NO");continue;
				}
				if(sum[b]-sum[a-1]>sum[d]-sum[c-1]) swap(a,c),swap(b,d);
				if(x1>x2) swap(x1,x2);
				if( seg::query(rt[a-1],rt[b],1,v,1,x1)==seg::query(rt[c-1],rt[d],1,v,1,x2) &&((sum[b]-sum[a-1]-x2+x1==sum[d]-sum[c-1])||(sum[b]-sum[a-1]-x1+x2==sum[d]-sum[c-1]) )) {
					puts("YES");
				}else{
					puts("NO");
				}
			}
		}		
	}
}
namespace sub2{
	const int v=100500;
	bitset<v>bt[N],t;
	void work() {
		for(int i=1;i<=n;i++) a[i]=read(),bt[i][a[i]]=(1),bt[i]^=bt[i-1],sum[i]=sum[i-1]+a[i];
		for(int i=1;i<=n;i++) {
			seg::update(rt[i],rt[i-1],1,v,a[i],1);
		}
		for(int i=1;i<=q;i++) {
			int a=read(),b=read(),c=read(),d=read();
			t=bt[b]^bt[a-1]^bt[c-1]^bt[d];
			int x1=t._Find_first();
			if(x1==t.size()) {
				if(sum[b]-sum[a-1]==sum[d]-sum[c-1]) {
					puts("YES");
				}else{
					puts("NO");
				}
			}else{
				int x2=t._Find_next(x1);
				if(t._Find_next(x2)!=t.size()) {
					puts("NO");continue;
				}
				if(sum[b]-sum[a-1]>sum[d]-sum[c-1]) swap(a,c),swap(b,d);
				if(x1>x2) swap(x1,x2);
				if( seg::query(rt[a-1],rt[b],1,v,1,x1)==seg::query(rt[c-1],rt[d],1,v,1,x2) &&((sum[b]-sum[a-1]-x2+x1==sum[d]-sum[c-1])||(sum[b]-sum[a-1]-x1+x2==sum[d]-sum[c-1]) )) {
					puts("YES");
				}else{
					puts("NO");
				}
			}
		}
	}
}
int main(){
	fil();
	n=read(),q=read();sub2::work();
	
	
	return 0;
}
