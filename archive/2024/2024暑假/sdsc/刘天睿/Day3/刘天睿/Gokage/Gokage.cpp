//#include<bits/stdc++.h>
//#define ll long long
//#define pii pair<int,unsigned int>
//#define fi first
//#define se second
//using namespace std;
//int read() {
//	char c=getchar();int h=0,tag=1;
//	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
//	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
//	return h*tag;
//}
//void fil() {
//	freopen("Gokage3.in","r",stdin);
//	freopen("Gokage.out","w",stdout);
//}
//#define ui unsigned int
//const int N=5e5+500;
//ui w[N],wx[N],sumwx[N],sumyb[N],sumar[N];
//ui siz[N];
//vector<int>s[N];
//int f[N][22];
//int dfn[N],tot=0;
//int dep[N];
//void dfs(int x,int fa) {
//	dfn[x]=++tot;
//	siz[x]=1;
//	f[x][0]=fa;
//	dep[x]=dep[fa]+1;
//	for(int y:s[x]) {
//		if(y==fa) continue;
//		dfs(y,x);
//		siz[x]+=siz[y];
//	}
//	sumar[x]=1;
//	for(int y:s[x]) {
//		wx[y]=(s[y].size()+1)*(siz[x]-siz[y]);
//		sumwx[x]+=wx[y];
//		sumyb[x]+=(siz[x]-siz[y]);
//		sumar[x]+=(s[y].size()+1);
//	}
//} 
//ui calc(int x,int fa) {
//	ui ans=w[x];
//	for(int y:s[x]) {
//		if(y==fa) continue;
//		ans+=calc(y,x);
//	}
//	return ans;
//}
//int n,q;
//
//void pre() {
//	for(int i=1;i<=20;i++) {
//		for(int j=1;j<=n;j++) {
//			f[j][i]=f[f[j][i-1]][i-1];
//		}
//	}
//}
//int kanc(int x,int k) {
//	for(int i=20;i>=0;i--) {
//		if((1<<i)<=k) x=f[x][i],k-=(1<<i);
//	}
//	return x;
//}
//ui down[N],tag[N],sum[N],dp[N];
//void redfs(int x) {
//	for(int y:s[x]) {
//		w[y]+=down[x];
//		down[y]+=tag[x];
//		down[x]=tag[x]=0;
//		redfs(y); 
//	}
//	sum[x]=w[x];
//	for(int y:s[x]) {
//		sum[x]+=sum[y];
//	}
//	dp[x]=w[x]*(siz[x]+1);
//	for(int y:s[x]) {
//		dp[x]+=(sum[y]*(siz[x]-siz[y]));
//	}
//}
//vector<pii>vec; 
//void work() {
//	memset(dp,0,sizeof dp);
//	redfs(1);
//	vec.clear();
//}
//int main() {
//	fil();
//	n=read(),q=read();
//	for(int i=1;i<n;i++) {
//		int u=read();
//		s[u].push_back(i+1);
//	}
//	for(int i=1;i<=n;i++) w[i]=read();
//	dfs(1,0);
//	work();
//	pre();
//	int B=1,cnt=0;
//	while(q--) {
//		int op=read(),x=read();
//		
//		
//		if(op==1) {
//			ui v=read();
//			w[x]+=v;
//			down[x]+=v,tag[x]+=v;
//			vec.push_back(pii(x,v));
//			cnt++;
//		if(cnt>=B) {
//			work();
//			cnt=0;
//		}
//		
//		} 
//		else {
//			ui add1=0,add2=0,ans=dp[x];
//			for(pii y:vec) {
//				if(y.fi==f[f[x][0]][0]) {
//					add1+=y.se;
//				}
//				int id=y.fi;
//				if(id==f[x][0]) {
//					add1+=y.se,add2+=y.se;
//				}
//				if(dfn[x]<=dfn[id]&&dfn[id]<=dfn[x]+siz[x]-1) {
//					if(id==x) {
//						add1+=y.se;
//						ans+=y.se*(sumwx[x]);
//					}else{
//						int delta=dep[x]-dep[id];
//						int _y=kanc(id,delta);
//						ans+=y.se*sumar[id]*(siz[x]-siz[_y]);
//					}
//				} 
//			}
//			ans+=add1*(siz[x]+1);
//			ans+=add2*(sumyb[x]); 
////			unsigned int ans=w[x]*(siz[x]+1);
////			int t=calc(x,0);
////			for(int i=0;i<s[x].size();i++) {
////				int y=s[x][i];
////				unsigned int res=calc(y,x);
////				ans+=(res*(siz[x]-siz[y]));
////			}
//			cout<<ans<<"\n";
//		}
//	}
//	return 0;
//}
#include<bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("Gokage.in","r",stdin);
	freopen("Gokage.out","w",stdout);
}
#define ui unsigned int
const int N=5e5+500;
ui w[N];
ui siz[N];
vector<int>s[N];
void dfs(int x,int fa) {
	siz[x]=1;
	for(int y:s[x]) {
		if(y==fa) continue;
		dfs(y,x);
		siz[x]+=siz[y];
	}
} 
ui calc(int x,int fa) {
	ui ans=w[x];
	for(int y:s[x]) {
		if(y==fa) continue;
		ans+=calc(y,x);
	}
	return ans;
}
int n,q;
void redfs(int x,int fa) {
	
}
void work() {
	redfs(1,0);
}
int main() {
	fil();
	n=read(),q=read();
	for(int i=1;i<n;i++) {
		int u=read();
		s[u].push_back(i+1);
	}
	for(int i=1;i<=n;i++) w[i]=read();
	dfs(1,0);
	while(q--) {
		int op=read(),x=read();
		if(op==1) {
			ui v=read();
			w[x]+=v;
			for(int y:s[x]) {
				w[y]+=v;
				for(int g:s[y]) {
					w[g]+=v;
				}
			}
		} else {
			unsigned int ans=w[x]*(siz[x]+1);
			int t=calc(x,0);
			for(int i=0;i<s[x].size();i++) {
				int y=s[x][i];
				unsigned int res=calc(y,x);
				ans+=(res*(siz[x]-siz[y]));
			}
			cout<<ans<<"\n";
		}
	}
	return 0;
}

