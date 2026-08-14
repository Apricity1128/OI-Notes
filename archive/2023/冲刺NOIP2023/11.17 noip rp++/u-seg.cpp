#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
const int N=4e5+100;
int rt[N],ans[N];
int n,c[N];
vector<int>s[N]; 
struct SEG{
	struct tree{
		int cnt,val,ls,rs;
	}t[N*40]; 
	#define ls(x) (t[x].ls)
	#define rs(x) (t[x].rs)
	#define mid (l+r>>1)
	void push_up(int p){
		t[p].cnt=t[ls(p)].cnt+t[rs(p)].cnt;
//		t[p].val=t[ls(p)].val+t[rs(p)].val;
		return ;
	}
	int merge(int p,int q,int l,int r) {
		if(!p||!q) return p+q;
		if(l==r) {
			if(t[p].cnt==0&&t[q].cnt==1) t[p].cnt=1;
//			if(t[p].val==0&&t[q].val!=0) t[p].cnt++;
//			t[p].val+=t[q].val;
			return p;
		} 		
		ls(p)=merge(ls(p),ls(q),l,mid);
		rs(p)=merge(rs(p),rs(q),mid+1,r);
		push_up(p);
		return p;
	}
	int cnt;
	int modify(int p,int l,int r,int x,int k){
		if(!p) p=++cnt;
		if(l==r) {
			if(t[p].cnt==0) {
				t[p].cnt=1;
			}
//			t[p].val+=k;
			return p;
		}
		if(x<=mid) ls(p)=modify(ls(p),l,mid,x,k);
		else rs(p)=modify(rs(p),mid+1,r,x,k);
		push_up(p);
		return p;
	}
	int dfs(int x,int fa){
		for(int i=0;i<s[x].size();i++) {
			int y=s[x][i];
			if(y==fa) continue;
			dfs(y,x);
			rt[x]=merge(rt[x],rt[y],0,n);
		}
		rt[x]=modify(rt[x],0,n,c[x],1);
		ans[x]=t[rt[x]].cnt;
	}
}t;
int main() {
//	freopen("a.in","r",stdin);
//	freopen("seg.out","w",stdout);
	n=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read();
		s[u].push_back(v);
		s[v].push_back(u);
	}
	for(int i=1;i<=n;i++) {
		t.cnt++;
		rt[i]=t.cnt;
		c[i]=read();
		if(c[i]==0) return 0;
	}		
	t.dfs(1,0);
	int m=read();
	for(int i=1;i<=m;i++) {
		printf("%d\n",ans[read()]);
	}
	return 0;
}
