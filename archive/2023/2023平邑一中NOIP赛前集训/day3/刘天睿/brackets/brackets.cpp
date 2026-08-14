#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	int h=0,tag=1;char c=getchar();
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("brackets.in","r",stdin);
	freopen("brackets.out","w",stdout);
}
//9:00 v
const int N=2e5+100;
int a[N];
struct SEG{
	#define ls(x) (x<<1)
	#define rs(x) (x<<1|1)
	#define mid (l+r>>1)
	int tree[N*4],tag[N*4];
	void push_up(int p){
		tree[p]=min(tree[ls(p)],tree[rs(p)]);
	}
	void build(int p,int l,int r){
		if(l==r) {
			tree[p]=a[l];
			return ;
		}
		build(ls(p),l,mid);
		build(rs(p),mid+1,r);
		push_up(p);
		return ;
	}
	void push_down(int p,int l,int r){
		if(!tag[p]) return ;
		tree[ls(p)]+=tag[p],tree[rs(p)]+=tag[p];
		tag[ls(p)]+=tag[p],tag[rs(p)] +=tag[p];
		tag[p]=0;
		return ;
	}
	void update(int p,int l,int r,int nl,int nr,int k){
		if(nl<=l&&r<=nr) {
			tag[p]+=k,tree[p]+=k;
			return ;
		}
		push_down(p,l,r);
		if(nl<=mid) update(ls(p),l,mid,nl,nr,k);
		if(mid<nr) update(rs(p),mid+1,r,nl,nr,k);
		push_up(p);
		return ;
	}
	int ask(int p,int l,int r,int x) {
		if(l==r) {
			return tree[p];
		}
		push_down(p,l,r);
		if(x<=mid) return ask(ls(p),l,mid,x);
		else return ask(rs(p),mid+1,r,x);
	}
}t;
char c[N];
int n,m;
int main(){
	fil();
	n=read(),m=read();
	for(int i=1;i<=n;i++) {
		scanf(" %c",&c[i]);
		a[i]=a[i-1]+(c[i]=='('?1:-1);
	}
	t.build(1,1,n);
	for(int i=1;i<=m;i++) {
		int op=read();
		if(op==1) {
			int x=read();
			if(c[x]=='(') continue;
			else t.update(1,1,n,x,n,+2);
			c[x]='(';
		}
		if(op==2) {
			int x=read();
			if(c[x]==')') continue;
			else t.update(1,1,n,x,n,-2);
			c[x]=')';
		}
		if(op==3) {
			if(t.tree[1]==0&&t.ask(1,1,n,n)==0) {
				printf("Meow\n");
			}else{
				printf("Wolf\n");
			}
		}
	}
	return 0;
}

