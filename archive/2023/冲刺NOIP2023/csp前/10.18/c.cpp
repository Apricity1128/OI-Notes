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
#define db double
const int N=3e3+500;
db a[N*100],t[N*100];
db dp[N][N];
double v(int x,int y){
	return fabs(a[y]-a[x])/(t[y]-t[x]);
}
//struct SEG{
//	int tree[N*4];
//	#define ls(x) (x<<1)
//	#define rs(x) (x<<1|1)
//	#define MID int mid=l+r>>1;
//	void push_up(int p){
//		tree[p]=min(tree[ls(p)],tree[rs(p)]);
//		return ;
//	}
//	void modify(int p,int l,int r,int x,int k){
//		if(l==r) {
//			tree[p]=min(tree[p],k);
//			return ;
//		}
//		MID;
//		if(x<=mid) modify(ls(p),l,mid,x,k);
//		else modify(rs(p),mid+1,r,x,k);
//		push_up(p);
//	}
//	//区间取 min 
//	void update(int p,int l,int r,int nl,int nr,int k){
//		if(nl<=l&&r<=nr) {
//			tag[p]=min(tag[p],)
//		}
//	}
//	int query(int p,int l,int r,int nl,int nr){
//		if(nl<=l&&r<=nr) {
//			return tree[p];
//		}
//		MID;
//		int ans=0;
//		if(nl<=mid) ans=max(ans,query(ls(p),l,mid,nl,nr));
//		if(mid<nr) ans=max(ans,query(rs(p),mid+1,r,nl,nr));
//		return ans;
//	}
//	
//}; 
struct node{
	db a,t;
};
vector<node>b,c;
int main(){
//	freopen("b.in","r",stdin);
	int n=read();
	db minn=0;
	b.push_back(node{0,0});
	c.push_back(node{0,0});
	for(int i=1;i<=n;i++) {
		t[i]=read();
		int x=read();
		a[i]=x;
		if(n>=3e3) {
			if(x>=0) b.push_back(node{x,t[i]});
			else c.push_back(node{x,t[i]});
		}
	}
	
	dp[0][0]=0;
	for(int i=1;i<=n;i++) {
		for(int j=0;j<i-1j++) {
			dp[i][j]=max(dp[i-1][j],v(i-1,i));	
		}
		if(i==1) {
			dp[i][0]=v(0,1);
		}
		for(int k=0;k<i-1;k++) {
			dp[i][i-1]=min(dp[i][i-1],max(dp[i-1][k],v(k,i)));
		}
	}
	
	db ans=0x3f3f3f3f;
	for(int i=0;i<n;i++) ans=min(ans,dp[n][i]);
	printf("%.12lf\n",ans);
	return 0;
}

