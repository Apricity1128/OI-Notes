#include <bits/stdc++.h>
using namespace std;
const int N=2e5+100;
void file(){
	freopen("trerone.in","r",stdin);
	freopen("trerone.out","w",stdout);
}
int a[N];
vector<int>s[N];
int n,m;

struct SEG{
	int tree[N*4],tag[N*4];
	#define MID int mid=l+r>>1;
	void push_up(int p){
		tree[p]=tree[p<<1]+tree[p<<1|1];
		return ;
	}
	void push_down(int p,int l,int r){
		MID;
		if(tag[p]==0) return ; 
		tree[p<<1]=(mid-l+1)-tree[p<<1];
		tree[p<<1|1]=(r-mid)-tree[p<<1|1];
		tag[p<<1]^=tag[p],tag[p<<1|1]^=tag[p];
		tag[p]=0;
	}
	void build(int p,int l,int r){
		if(l==r){
			tree[p]=a[l];
			return ;
		}
		MID;
		build(p<<1,l,mid);
		build(p<<1|1,mid+1,r);
		push_up(p);
		return ;		
	}
	void update(int p,int l,int r,int nl,int nr){
		if(nl<=l&&r<=nr) {
			tag[p]^=1;
			tree[p]=(r-l+1)-tree[p];
			return ;
		}
		MID;
		push_down(p,l,r);
		if(nl<=mid) update(p<<1,l,mid,nl,nr);
		if(mid<nr) update(p<<1|1,mid+1,r,nl,nr);
		push_up(p);
		return ;
	}
	int query(int p,int l,int r,int nl,int nr){
		if(nl<=l&&r<=nr){
			return tree[p];
		}
		push_down(p,l,r);
		MID;
		int ans=0;
		if(nl<=mid) ans+=query(p<<1,l,mid,nl,nr);
		if(mid<nr) ans+=query(p<<1|1,mid+1,r,nl,nr);
		push_up(p);
		return ans;
	}
	int cnt=0;
	int id[N],siz[N];
	void dfs1(int x,int fa){
		siz[x]=1;
		id[x]=++cnt;
		for(int i=0;i<s[x].size();i++){
			int y=s[x][i];
			if(y==fa) continue;
			dfs1(y,x);
			siz[x]+=siz[y];
		}
	}
	int ask(int x){
		return query(1,1,n,id[x],id[x]+siz[x]-1);
	}
	void modify(int x){
		update(1,1,n,id[x],id[x]+siz[x]-1);
		return ;
	}
}t;
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h; 
}
int main(){
	n=read(),m=read();
	for(int i=1;i<=n;i++){
		char x;
		scanf("%c",&x);
		a[i]=x-'0';	
	}	
	
	t.build(1,1,n);
	for(int i=1;i<=m;i++){
		int opt=read(),x=read(),y=read();
		if(opt==1){
			cout<<t.query(1,1,n,x,y)<<endl;
//			printf("%d\n",;
		}else{
			t.update(1,1,n,x,y);
		}
	}
	return 0;
}
