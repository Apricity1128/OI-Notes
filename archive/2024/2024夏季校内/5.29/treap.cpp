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
struct fhq{
	struct treap{
		int rnd,val,siz,ls,rs;
	}t[N];	
	int cnt;
	int new_node(int k) {
		t[++cnt].rnd=mt(),t[cnt].val=k,t[cnt].siz=1;return cnt;
	}
	void push_up(int p) {
		t[p].siz=t[ls(p)].siz+t[rs(p)].siz+1;
	}
	void split(int p,int &x,int &y,int k) {
		if(!p) return x=y=0,void();
		if(t[p].val<=k) {
			x=p;
			split(rs(p),rs(p),y,k);
			push_up(p);return ;
		}else{
			y=p;
			split(ls(p),x,ls(p),k);
			push_up(p);return ;
		}
	}
	int merge(int a,int b) {
		if(t[a].rnd<t[b].rnd) {
			t[a].rs=merge(t[a].rs,b);
			push_up(a);return a;
		} else{
			t[b].ls=merge(a,t[b].ls);
			push_up(b);return b;		
		}
	} 
	int find_kth(int rt,int k) {
		int p=rt[];
		while(1) {
			if(t[ls(p)].siz+1==k) return t[p].val;
			else if(t[ls(p)].siz+1<k) p=rs(p),k-=(t[ls(p)].siz+1);
			else p=ls(p);
		}
	} 
};
struct seg{
	int tree[N*4];
};
int main(){
	//fil();

	return 0;
}


