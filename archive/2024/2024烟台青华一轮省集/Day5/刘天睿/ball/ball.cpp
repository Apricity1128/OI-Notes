#include <bits/stdc++.h>
#define ull unsigned long long
#define pii pair<int,int>
#define fi first
#define se second
#define int long long
using namespace std;
inline int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("ball1.in","r",stdin);
	freopen("ball.out","w",stdout);
}
const int N=5050;
int n,k,ls[N],rs[N],p[N];
ull rnd[N];
namespace sub1{
	const int N=15;
	int a[N],tag;
	void sub1_dfs(int x,int pre,int id) {
		if(a[x]!=0) return tag=1,void();
		if(a[rs[x]]!=0&&a[ls[x]]!=0)  return a[x]=id,void();
		if(pre==0) {
			if(a[ls[x]]==0) sub1_dfs(ls[x],0,id);
			else if(a[rs[x]]==0) sub1_dfs(rs[x],1,id); 
		}else {
			if(a[rs[x]]==0) sub1_dfs(rs[x],1,id);
			else if(a[ls[x]]==0) sub1_dfs(ls[x],0,id);
		} 
	}
	ull h=0;
	void hash(int x) {
		h=(h*1145+rnd[a[x]]^131);
		if(ls[x]) hash(ls[x]);
		if(rs[x]) hash(rs[x]);
	}
	int q[N];
	void sub1() {
		a[0]=1;
		q[1]=2,q[2]=1,q[3]=3;
		for(int i=1;i<=k;i++) sub1_dfs(p[q[i]],1,q[i]);
		for(int i=1;i<=k;i++) q[i]=i;
		set<ull>st;
		do{
			for(int i=0;i<(1<<k);i++) {
				for(int j=1;j<=n;j++) a[j]=0;
				for(int j=1;j<=k;j++) {
					if(i&(1<<(j-1))) sub1_dfs(p[q[j]],1,q[j]);
					else sub1_dfs(p[q[j]],0,q[j]);
				}
				h=0;
				hash(1); 
				if(tag==0) {
					st.insert(h);
				}
				tag=0;
			}
		}while(next_permutation(q+1,q+1+k));
		cout<<st.size()<<endl;
		return ;
	}	
}
#define ll long long
const int mod=1e9+7;
namespace sub2{
	int h[N],lim[N],dep[N];
	void dfs(int x) {
		h[x]=n-dep[x]+1;
		if(rs[x]) dep[rs[x]]=dep[x]+1,dfs(rs[x]);
	}
	void work() {
		dep[1]=1;
		dfs(1);	
		ll ans=0;
		for(int i=1;i<=k;i++) lim[i]=h[p[i]];
		sort(lim+1,lim+1+k);
		for(int i=1;i<=k;i++) if(lim[i]>k) lim[i]=k;
		ans=1;
		for(int i=1;i<=k;i++) ans=ans*(lim[i]-(i-1))%mod;
		cout<<ans<<endl;return ; 
	}
}
signed main() {
//	fil();
	n=read(),k=read();
	for(int i=1;i<=k;i++) p[i]=read();
	int tag=1;
	for(int i=1;i<=n;i++) {
		ls[i]=read(),rs[i]=read(); 
		if(ls[i]!=0) tag=0;
	}
	srand(time(0));
	for(int i=1;i<=n;i++) rnd[i]=rand()*rand();
	if(n<=13&&k<=7) sub1::sub1();
	else if(tag) sub2::work();
	else cout<<1<<endl;
	return 0;
}
/*
10 7
1 9 1 9 8 1 5
0 2
0 3
0 4
0 5
0 6
0 7
0 8
0 9
0 10
0 0
*/
