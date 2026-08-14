#include <bits/stdc++.h>
#define ll long long
#define INF 0x7ffffff
using namespace std;
const int N=5e5+100;
int tree[N*4];
void push_up(int p){
	tree[p]=max(tree[p*2],tree[p*2+1]);
	return ;
}
void update(int p,int l,int r,int x,int k){
	if(l==r) {
		tree[p]+=k;
		return ;
	}
	int mid=(l+r)/2;
	if(x<=mid) update(p*2,l,mid,x,k);
	else update(p*2+1,mid+1,r,x,k);
	push_up(p);
}
void modify(int p,int l,int r,int x,int k){
	if(l==r) {
		tree[p]=k;
		return ;
	}
	int mid=(l+r)/2;
	if(x<=mid) update(p*2,l,mid,x,k);
	else update(p*2+1,mid+1,r,x,k);
	push_up(p);
}
long long query(int p,int l,int r,int nl,int nr) {
	if(nl<=l&&r<=nr) {
		return tree[p];
	}
	int mid=(l+r)/2;
	ll ans=-INF;
	if(nl<=mid) ans=max(ans,query(p*2,l,mid,nl,nr));
	if(mid<nr) ans=max(ans,query(p*2+1,mid+1,r,nl,nr));
	return ans;
}
int tag[N];
int main(){
//	freopen("civil.in","r",stdin);
//	freopen("civil.out","w",stdout);
	int n;
	cin>>n;
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=n;j++) {
			scanf("%d",&v[i][j]);
		}
	}
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++) {
			scanf("%d",&p[i][j]);
			p[i][j]++;
			tag[p[i][j]]++;
			update(1,1,n*n,p[i][j],v[i][j]);
		}
	}
	
	for(int i=1;i<=n*n;i++){
		if(tag[i]==0){
			modify(1,1,n*n,i,-INF);
		}
	}
	
//	for(int i=1;)
	int q;
	cin>>q;
	n=n*n;
	int x,y,pp,A,B,C;
while(q--) {
	scanf("%d%d%d%d%d%d",&x,&y,&pp,&A,&B,&C);
	if(tag[p[x][y]]==0)  
	update(1,1,n,p[x][y],-w[x][y]);
	p[x][y]=pp;
	update(1,1,n,p[x][y],w[x][y]);
	ll ans=query(1,1,n,l,1,n);
		
}
	
	return 0;
}

