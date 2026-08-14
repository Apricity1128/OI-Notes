#include <bits/stdc++.h>
#define ll long long
const int DEBUG=1;
#define debug if(DEBUG==1)
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("array.in","r",stdin);
	freopen("array.out","w",stdout);
}
const int N=2e5+500;
int a[N];
struct SEG{
	int tree[N*4],tag[N*4],tsum[N*4];
	//区间加，单点历史和
	void down(int p,int t1){
		//cnt,tree,tsum,tag,tagsum,len
		tree[p]=tree[ls(p)]+tree[rs(p)];
		tsum[p]=tsum[ls(p)]+tsum[rs(p)];
	} 
	void down(int u,int v,int l,int r){
		tsum[u]+=cnt[v]*tree[u]+tagsum[v]*(r-l+1);
		tagsum[u]+=tagsum[v]+tag[u]*cnt[v];
		tree[u]+=tag[v]*(r-l+1);
		cnt[u]+=cnt[v];
		tag[u]+=tag[v];
		return ;
	}
	void push_down(int p,int l,int r){
		MID;
		down(ls(p),p,l,mid);
		down(rs(p),p,mid+1,r);
		cnt[p]=tag[p]=tagsum[p]=0;
		return ;
	} 
	void update(int p,int l,int r,int nl,int nr,int k){
		if(nl<=l&&r<=nr) {
			tree[p]+=k*(r-l+1);
			tsum[p]+=
		}
	} 
	
};
int main(){
	//fil();
	int n=read();
	for(int i=1;i<=n;i++) a[i]=read();
	for(int i=1;i<=n;i++) {
		
	}
	return 0;
}

