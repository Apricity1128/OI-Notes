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
const int N=3e5+100;
int a[N],b[N];
struct SEG{
	int tree[N*4];
	const int inf=1e9;
	#define ls(x) (x<<1)
	#define rs(x) (x<<1|1)
	void push_up(int p){
		tree[p]=min(tree[ls(p)],tree[rs(p)]);
		return ;
	}
	#define MID int mid=l+r>>1;
	void build(int p,int l,int r) {
		if(l==r) {
			tree[p]=a[l];
			return ;
		}
		MID;
		build(ls(p),l,mid);
		build(rs(p),mid+1,r);
		push_up(p);
		return ;
	}
	void update(int p,int l,int r,int x,int k){
		if(l==r) {
			tree[p]=k;
			return ;
		}
		MID;
		if(x<=mid) update(ls(p),l,mid,x,k);
		else update(rs(p),mid+1,r,x,k);
		push_up(p);
		return ;
	}
	int query(int p,int l,int r,int nl,int nr){
		if(nl<=l&&r<=nr) {
			return tree[p];
		}
		MID;int ans=inf;
		if(nl<=mid) ans=min(ans,query(ls(p),l,mid,nl,nr));
		if(mid<nr) ans=min(ans,query(rs(p),mid+1,r,nl,nr));
		return ans;
	}
}t;
int n;
int cnt[N],pos[N];
queue<int>q[N];
int main(){
	int T=read();
while(T--) {
	n=read();
	for(int i=1;i<=n;i++) while(!q[i].empty()) q[i].pop();
	int cf=0;
	for(int i=1;i<=n;i++) cnt[i]=0;
	for(int i=1;i<=n;i++) a[i]=read(),cnt[a[i]]++;
	for(int i=1;i<=n;i++) b[i]=read(),cnt[b[i]]--;
	int tag=0;
	for(int i=1;i<=n;i++) if(cnt[i]) {
		puts("NO");
		tag=1;
		break;
	}
	if(tag) continue;
	t.build(1,1,n);
	for(int i=1;i<=n;i++) {
		q[a[i]].push(i);
	}
	for(int i=1;i<=n;i++) pos[i]=q[b[i]].front(),q[b[i]].pop();
	for(int i=1;i<=n;i++) {
			if(t.query(1,1,n,1,pos[i])==b[i]) {
				t.update(1,1,n,pos[i],(1e8));
			}else{
				puts("NO");
				tag=1;break;
			}
	}
	if(!tag) puts("YES");
}
	
	//fil();
	return 0;
}

