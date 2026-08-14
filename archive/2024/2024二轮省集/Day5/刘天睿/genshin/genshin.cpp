#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi firest
#define se second
using namespace std;
void fil() {
	freopen("genshin.in","r",stdin);
	freopen("genshin.out","w",stdout);
}
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
const int mod=1e9+7,_c=154154154,N=5e5+505; 
vector<int>v[N];
int w[N];
int ksm(int a,int b) {
	if(b==0) return 1;
	if(b==1) return a%mod;
	int s=ksm(a,b/2);s=s*s%mod;
	if(b%2==1) s=s*a%mod;
	return s%mod; 
}
int n,m,B;
namespace sub1{
	const int N=200;
//	vector<int>s[N];
//	struct node{
//		int v,w;
//		bool operator < (const node a) {
//			return w>a.w;
//		}
//	};
//	priority_queue<node>q;
//	void dij(int x) {
//				
//	}
	int f[N][N];
	const int inf=1e15;
	void work() {
		for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) if(i!=j) f[i][j]=inf;
		for(int i=1;i<=n;i++) {
			for(int j=1;j<=n;j++) {
				if(i==j) continue;
				int tag=1;
				for(int k:v[i]) {
					if(k==j) {
						tag=0;break;
					}
				}
				if(tag==1) f[i][j]=w[i];
			}
		}
		for(int k=1;k<=n;k++) {
			for(int i=1;i<=n;i++) {
				for(int j=1;j<=n;j++) {
					f[i][j]=min(f[i][j],f[i][k]+f[k][j]);
				}
			}
		}	
		int ans=0;
		for(int i=1;i<=n;i++) {
			for(int j=1;j<=n;j++) {
				if(f[i][j]>=inf) ans+=_c*ksm(B,(i-1)*n+j)%mod,ans%=mod;
				else ans+=f[i][j]*ksm(B,(i-1)*n+j)%mod,ans%=mod;
			}
		}
		cout<<ans<<endl;
	}
}
const int inf=1e12+10;
//namespace sub2{
//	struct seg{	
//		struct tree{
//			int m1,m2;
//			tree(){
//				m1=m2=inf;
//			}
//		}t[N*4];	
////		seg(){
////			for(int i=1;i<=n*4;i++) t[p]=inf;
////		}
//		#define ls(x) (x<<1)
//		#define rs(x) (x<<1|1)
//		#define mid (l+r>>1)
//		tree merge(tree a,tree b) {
//			tree tc;
//			vector<int>v;
//			v.push_back(a.m1),v.push_back(b.m1),v.push_back(a.m2),v.push_back(b.m2);
//			sort(v.begin(),v.end());
//			tc.m1=v[0],tc.m2=v[1];
//			return tc;
//		}
//		void push_up(int p) {
//			t[p]=merge(t[ls(p)],t[rs(p)]);
//			return ;
//		}
//		void update(int p,int l,int r,int x,int k) {
//			if(l==r) {
//				if(t[p].m1<=k) {
//					t[p].m2=t[p].m1;
//					t[p].m1=k;
//				}else if(t[p].m2<k) {
//					t[p].m2=k;
//				}  
//				return ;
//			}
//			if(x<=mid) update(ls(p),l,mid,x,k);
//			else update(rs(p),mid+1,r,x,k);
//			push_up(p);
//		}
//		tree query(int p,int l,int r,int nl,int nr) {
//			if(nl<=l&&r<=nr) {
//				return t[p];
//			}
//			tree ans;
//			if(nl<=mid) ans=merge(ans,query(ls(p),l,mid,nl,nr));
//			if(mid<nr) ans=merge(ans,query(rs(p),mid+1,r,nl,nr));
//			return ans;
//		}
////		void upd(int p,int l,int r,int x,int k) {
////			if(l==r) {
////				t[p]=min(t[p],k);
////				return ;
////			}
////			if(x<=mid) upd(ls(p),l,mid,x,k);
////			else upd(rs(p),mid+1,r,x,k);
////			t[p]=min(t[ls(p)],t[rs(p)]); 
////		}
////		int query(int p,int l,int r,int nl,int nr) {
////			if(nl<=l&&r<=nr) {
////				return t[p];
////			}
////			int ans=inf;
////			if(nl<=mid) ans=min(ans,query(ls(p)),l,mid,nl,nr);
////			if(mid<nr) ans=min(ans,query(rs(p),mid+1,r,nl,nr));
////			return ans;
////		}
//	}t;
//	void work() {
//				int ans=0,sum=0;
//		for(int i=1;i<=n;i++) {
//			sum=sum+ksm(B,i)%mod;
//			sum%=mod;
//		}
//		for(int i=1;i<=n;i++) {
//			for(int x:v[i])
//			t.update(1,1,n,x,w[i]);
//		}
//		for(int i=1;i<=n;i++) {
//			if(v[i].size()==1) {
//				ans+=w[i]*ksm(B,(i-1)*n)%mod*sum%mod;
//				ans%=mod;
//				ans=(ans-w[i]*ksm(B,(i-1)*n+(v[i][0]))%mod+mod)%mod;
//				int x=v[i][0];
//
//			}else{
//				ans+=w[i]*ksm(B,(i-1)*n)%mod*sum%mod;
//				ans%=mod;
//			}
//		}
//	}
//}
signed main() {
	fil();
	n=read(),B=read();
	int maxk=0;
	for(int i=1;i<=n;i++) {
		w[i]=read();
		int k=read();
		maxk=max(maxk,k);
		for(int j=1;j<=k;j++) v[i].push_back(read());
	} 
	if(n<=154) sub1::work();
	else if(maxk==0) {
		int ans=0,sum=0;
		for(int i=1;i<=n;i++) {
			sum=sum+ksm(B,i)%mod;
			sum%=mod;
		}
		for(int i=1;i<=n;i++) {
			ans+=w[i]*ksm(B,(i-1)*n)%mod*sum%mod;
			sum%=mod;
		}
		cout<<sum<<endl;return 0;
	}else if(maxk<=2) {
//		sub2::work();
	}
	return 0;
}

