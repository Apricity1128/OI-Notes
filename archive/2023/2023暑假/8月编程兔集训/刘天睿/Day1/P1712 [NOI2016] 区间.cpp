#include <bits/stdc++.h>
using namespace std;
const int N=5e5+100;
#define int long long
int read(){
	int h=0;char c=getchar();
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+c-'0',c=getchar();
	return h;
}
int n,m;
int a[N];
struct edge{
	int l,r,val;
};
bool cmp(edge a,edge b) {
	return a.val>b.val;
}
struct SEG{
	int tree[N*4],tag[N*4];
	#define MID int mid=l+r>>1;
	void push_up(int p){
		tree[p]=max(tree[p<<1],tree[p<<1|1])
	}
	void push_down(int p){
		tree[p<<1]+=tag[p],tree[p<<1|1]+=tag[p];
		tag[p<<1]+=tag[p],tag[p<<1|1]+=tag[p];
	}
	void update(int p,int l,int r,int nl,int nr,int k){
		if(nl<=l&&r<=nr) {
			tree[p]+=k;
			tag[p]+=k;
			return ;	
		}
		MID;
		if(nl<=mid) update(p<<1,l,mid,nl,nr,k);
		if(mid<nr) update(p<<1|1,mid|1,r,nl,nr,k);
		push_up(p);
	}	
};
int main(){
	n=read(),m=read();
	for(int i=1;i<=n;i++) {
		int l=read(),r=read();
		e[i]=edge{l,r,r-l};
	}
	sort(e+1,e+1+n,cmp);
	for(int i=1;i<=n;i++) {
			
	}
	return 0;
}

