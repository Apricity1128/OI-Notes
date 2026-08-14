#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
const int N=4.5e5+100;
struct SEG{
	int tree[N*32],tag[N*32],ls[N*32],rs[N*32],cnt=1;
	#define MID int mid=l+r>>1;
	inline void push_up(int p){
		tree[p]=tree[ls[p]]+tree[rs[p]];
		return ;
	}
	inline void push_down(int p,int l,int r){
		if(tag[p]==-1) return ;
		if(!ls[p]) ls[p]=++cnt;
		MID;
		tree[ls[p]]=tag[p]*(mid-l+1),tag[ls[p]]=tag[p];
		if(!rs[p]) rs[p]=++cnt;
		tree[rs[p]]=tag[p]*(r-mid),tag[rs[p]]=tag[p];
		tag[p]=-1;
		return ;
	}
	int update(int p,int l,int r,int nl,int nr,int k){
		if(!p) p=++cnt;
		if(nl<=l&&r<=nr) {
			tree[p]=k*(r-l+1);
			tag[p]=k;
			return p;
		}
		MID;
		push_down(p,l,r);
		if(nl<=mid) ls[p]=update(ls[p],l,mid,nl,nr,k);
		if(mid<nr)  rs[p]=update(rs[p],mid+1,r,nl,nr,k);
		push_up(p);
		return p;
	}
}t; 
int main(){
	int n=read(),q=read();
	memset(t.tag,-1,sizeof t.tag);
	for(int i=1;i<=q;i++){
		int l=read(),r=read(),opt=read();
		t.update(1,1,n,l,r,opt%2);
		printf("%d\n",n-t.tree[1]);		
	}
	return 0;
}
