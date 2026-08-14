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
const int N=1e5+100;
struct treap{
	int ls,rs,val,siz,rnd;
}t[N];
int cnt;
int new_node(int k) {
	t[++cnt].siz=1,t[cnt].rnd=rand(),t[cnt].val=k;
	return cnt;
}
#define ls(x) (t[x].ls)
#define rs(x) (t[x].rs)
void push_up(int p) {
	t[p].siz=t[ls(p)].siz+t[rs(p)].siz+1;
}
void split(int p,int &x,int &y,int k) {
	if(!p) {
		x=y=0;
		return ;
	}
	if(t[p].val<=k) {
		//split rs
		x=p;
		split(rs(p),rs(p),y,k);
	}else{
		y=p;
		split(ls(p),x,ls(p),k);
	}
	push_up(p);
}
int merge(int a,int b){
	if(!a||!b) return a+b;
	if(t[a].rnd<t[b].rnd) {
		t[a].rs=merge(rs(a),b);
		push_up(a);
		return a;
	}else{
		t[b].ls=merge(a,ls(b));
		push_up(b);
		return b; 
	}
}
int find_kth(int p,int k) {
	while(1) {
		if(k<t[ls(p)].siz+1) p=ls(p);
		else if(k==t[ls(p)].siz+1) return t[p].val;
		else k-=(t[ls(p)].siz+1),p=rs(p); //
	}
}
int x,y,z,root;
int main(){
	//fil();
	srand(time(0));
	int n=read();
	for(int i=1;i<=n;i++) {
		int op=read(),k=read();
		if(op==1) {
			split(root,x,y,k);
			root=merge(merge(x,new_node(k)),y);
		}
		if(op==2) {
			split(root,x,z,k);
			split(x,x,y,k-1);
			y=merge(ls(y),rs(y)); //
			root=merge(merge(x,y),z);
		}
		if(op==3) {
			split(root,x,y,k-1);
			printf("%d\n",t[x].siz+1);
			root=merge(x,y);
		}
		if(op==4) {
			printf("%d\n",find_kth(root,k));
		}
		if(op==5){
			split(root,x,y,k-1);
			printf("%d\n",find_kth(x,t[x].siz));
			root=merge(x,y);
		}
		if(op==6){
			split(root,x,y,k);
			printf("%d\n",find_kth(y,1));
			root=merge(x,y);
		}
	}
	return 0;
}


