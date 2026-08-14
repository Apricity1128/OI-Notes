#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
const int N=1e5+100;
struct treap{
	int ls,rs,val,rnd,siz,tag;
}t[N];
int cnt;
int new_node(int k) {
	t[++cnt].rnd=rand()*rand(),t[cnt].siz=1,t[cnt].tag=0;
	t[cnt].val=k;return cnt;
}
#define ls(x) (t[x].ls)
#define rs(x) (t[x].rs)
void push_up(int p) {
	t[p].siz=t[ls(p)].siz+t[rs(p)].siz+1;
}
void push_down(int p){
	if(t[p].tag==0) return ;
	swap(ls(p),rs(p));
	t[ls(p)].tag^=1,t[rs(p)].tag^=1;
	t[p].tag=0;
}
void split(int p,int &x,int &y,int k){
	if(!p) {
		x=y=0;
		return ;
	}
	push_down(p);
	if(t[ls(p)].siz+1<=k) {
		x=p;
		split(rs(p),rs(p),y,k-(t[ls(p)].siz+1));
		push_up(p);
	}else{
		y=p;
		split(ls(p),x,ls(p),k);
		push_up(p);
	}
} 
int merge(int a,int b){
	if(!a||!b) return a+b;
	if(t[a].rnd<t[b].rnd) {
		push_down(a);
		t[a].rs=merge(t[a].rs,b);
		push_up(a);
		return a;
	}else{	
		push_down(b);
		t[b].ls=merge(a,ls(b));
		push_up(b);
		return b;
	}
}
int a[N];
void print(int x){
	push_down(x); //
	if(t[x].ls) print(ls(x));
	printf("%d ",t[x].val);
	if(t[x].rs) print(rs(x));
}
int rt,x,y,z;
int main() {
	srand(time(0));
	int n=read(),m=read();
	for(int i=1;i<=n;i++) {
//		a[i]=i;
		rt=merge(rt,new_node(i));
	}
	for(int i=1;i<=m;i++) {
		int l=read(),r=read();
		split(rt,rt,y,r); //
		split(rt,x,rt,l-1);
//		cout<<t[rt].siz<<endl;
		t[rt].tag^=1; 
		rt=merge(merge(x,rt),y);
//		cout<<t[rt].siz<<endl;
		
	}
	print(rt);
	return 0;
}
