#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
const int N=5e5+500;
inline int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("immutable.in","r",stdin);
	freopen("immutable.out","w",stdout);
}
struct line{
	int k,b;
}li[N];
int calc(int id,int x) {
	return li[id].k*x+li[id].b;
}
//struct seg{
//	int tree[N*4];
//	#define ls(x) (x<<1)
//	#define rs(x) (x<<1|1)
//	#define mid (l+r>>1)
//	void update(int p,int l,int r,int v) {
//		int &u=t[p];
//		if(calc(t[p],mid)<calc(v,mid)) swap(v,u);
//		if(calc(t[p],l)>calc(v,l)) update(ls(p),l,mid,v);
//		if(calc(t[p],r)>calc(v,r)) update(rs(p),mid+1,r,v); 
//	}	
//	int query(int p,int l,int r,int x) {
//		int ans=calc(t[p],x);
//		if(x<=mid) return max(ans,query(ls(p),l,mid,x));
//		else return max(ans,query(rs(p),mid+1,r,x));
//	} 
//}t1,t2;
int n;int h[N],L[N],R[N];
stack<int>st;
int res;
const int B=5e5+5;
//void work() {
//	for(int i=1;i<=n;i++) {
//		li[++cnt]=line{h[i],-h[i]*i};
//		t1.update(1,1,B,cnt);
//					
//	}
//}
void work1(int dep,int l,int r,int val) {
	int ans=0,pos=0;
	for(int i=l;i<=r;i++) {
		if(h[i]*(r-i+1)>ans) {
			ans=h[i]*(r-i+1); 
			pos=i; 
		}
	} 
	if(dep<3) {
		work1(dep+1,l,pos-1,val+ans);
		int t=h[pos];
		for(int i=pos;i<=r;i++) h[i]-=t;
		work1(dep+1,pos,r,val+ans);
		for(int i=pos;i<=r;i++) h[i]+=t;
	}
	if(dep==3) {
		res=max(res,val+ans);return ;
	}
} 
void work2() {
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=n;j++) {
						
		}
	}
}
void work3() {
//	work4();
}
void work4() {
	st.push(0);
	h[0]=-1;
	for(int i=1;i<=n;i++) {
		while(!st.empty()&&h[st.top()]>h[i]) R[st.top()]=i,st.pop();
		st.push(i);
	}
	while(!st.empty()) st.pop();
	st.push(n+1);
	for(int i=n;i>=1;i--) {
		while(!st.empty()&&h[st.top()]>h[i]) L[st.top()]=i,st.pop();
		st.push(i);
	}
	int ans=0;
	for(int i=1;i<=n;i++) {
		if(R[i]==0) R[i]=n+1;
		ans=max(ans,(R[i]-L[i]-1)*h[i]);
	}
	cout<<ans<<" "<<ans<<" "<<ans<<endl;
}
signed main() {
//	fil();
	n=read();
	int cmp=1;
	for(int i=1;i<=n;i++) {
		h[i]=read();
		cmp&=(h[i]>=h[i-1]);
	}
	work4();
//	if(cmp) return work1(1,1,n,0),printf("%lld\n",res),0;
//	if(n<=500) work2();
//	else if(n<=5000) work3();
//	else work4();
//	for(int i=1;i<=n;i++) {
//	
//	}
	return 0;
}

