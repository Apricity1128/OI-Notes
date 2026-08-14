#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
const int N=4e4+100;
int n;
struct SEG{
	int tree[N*4],tag[N*4];
	#define ls(x) (x<<1)
	#define rs(x) (x<<1|1)
	void push_up(int p) {
		tree[p]=max(tree[ls(p)],tree[rs(p)]);
		return ;
	}
	#define MID int mid=l+r>>1;
	
	void push_down(int p,int l,int r){
		tree[ls(p)]+=tag[p],tree[rs(p)]+=tag[p];
		tag[ls(p)]+=tag[p],tag[rs(p)]+=tag[p];
		tag[p]=0;
		return ;
	}
	void build(int p,int l,int r){tree[p]=0;
			tag[p]=0;
		if(l==r) {
			
			return ;
		}
		MID;
		build(ls(p),l,mid);
		build(rs(p),mid+1,r);
		push_up(p);
		return ;
	}
	void update(int p,int l,int r,int nl,int nr,int k){
		if(nl<=l&&r<=nr) {
			tree[p]+=k;
			tag[p]+=k;
			return ;
		}
		MID;
		push_down(p,l,r);
		if(nl<=mid) update(ls(p),l,mid,nl,nr,k);
		if(mid<nr) update(rs(p),mid+1,r,nl,nr,k);
		push_up(p);
		return ;
	}
	int query(int p,int l,int r,int nl,int nr){
		if(nl<=l&&r<=nr) {
			return tree[p];
		} 
		push_down(p,l,r);
		MID;
		int ans=0;
		if(nl<=mid) ans=max(ans,query(ls(p),l,mid,nl,nr));
		if(mid<nr) ans=max(ans,query(rs(p),mid+1,r,nl,nr));
		return ans; 
	}
	void modify(int p,int l,int r,int nl,int nr,int k){
		if(nl<=l&&r<=nr) {
			tree[p]+=k;
			tag[p]=1;
			return ;
		}
		MID;
		push_down(p,l,r);
		if(nl<=mid) update(ls(p),l,mid,nl,nr,k);
		if(mid<nr) update(rs(p),mid+1,r,nl,nr,k);
		push_up(p);
		return ;
	}
}t;
int dp[N],a[N],pre[N],pos[N];
int main(){
	int k;
	n=read(),k=read();
	for(int i=1;i<=n;i++) {
		a[i]=read();
		pre[i]=pos[a[i]];
		pos[a[i]]=i;
//		cout<<pre[i]<<" ";
	}
	for(int i=1;i<=k;i++) {
		
		for(int j=i;j<=n;j++) {
			
			if(pre[j]<=j-1) t.update(1,0,n,pre[j],j-1,1);
			dp[j]=t.query(1,0,n,0,j-1);
//			cout<<dp[j]<<" ";
		}
//		cout<<endl;
		t.build(1,0,n);
		for(int j=1;j<=n;j++) t.update(1,0,n,j,j,dp[j]);
	}
	cout<<dp[n];
	return 0;
}

