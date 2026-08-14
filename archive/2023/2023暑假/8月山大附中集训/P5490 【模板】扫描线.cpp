#include <bits/stdc++.h>
using namespace std;
#define ll long long

const int N=2e5+100;
//扫描线
struct SEG{
	int tree[N*4],tag[N*4],tcnt[N*4];
	void push_up(int p) {
		tree[p]=min(tree[p<<1],tree[p<<1|1]);
		tcnt[p]=0;
		if(tree[p]==tree[p<<1]) tcnt[p]+=tcnt[p<<1];
		if(tree[p]==tree[p<<1|1]) tcnt[p]+=tcnt[p<<1|1];
		return ;
	}
	#define MID int mid=l+r>>1;
	void push_down(int p,int l,int r){
		tree[p<<1]+=tag[p],tree[p<<1|1]+=tag[p];
		tag[p<<1]+=tag[p],tag[p<<1|1]+=tag[p];
		tag[p]=0;
		return ;
	}
	void update(int p,int l,int r,int nl,int nr,int k){
		if(nl<=l&&r<=nr) {
			tree[p]+=k;
			return ;
		}
		push_down(p,l,r);
		MID;
		if(nl<=mid) update(p<<1,l,mid,nl,nr,k);
		if(mid<nr) update(p<<1|1,mid+1,r,nl,nr,k);
		push_up(p);
		return ;
	}
};
int read(){
	int h=0;char c=getchar();
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+c-'0',c=getchar();
	return h;
}
struct edge{
	int x,l,r,k;
}e[N*2];
int main(){
	int n=read();
	for(int i=1;i<=n;i++) {
		int x1=read(),y1=read(),x2=read(),y2=read();
		if(x1>x2) swap(x1,x2);
		if(y1>y2) swap(y1,y2);
		e[i].x=x1,e[i].k=1,e[i].l=y1,e[i].r=y2;
		e[i+n].x=x2,e[i+n].k=-1,e[i+n].l=y1,e[i+n].r=y2;
		X[i]=x1,X[i+n]=x2,Y[i]=y1,Y[i+n]=y2;
	}
	n=n*2;
	sort(X+1,X+1+n);sort(Y+1,Y+1+n);
	int tot1=unique(X+1,X+1+n)-X-1,tot2=unique(Y+1,Y+1+n)-Y-1;
	for(int i=1;i<=n;i++) {
		e[i].x=
	}
	return 0;
}
