#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
int n,m;
const int N=1e5+500;
int black[N],d1[N];
struct node{
	int v,w;
};
vector<node>s[N];
int max1,id1,max2,id2;
int d2[N];
void dfs1(int x,int fa){
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].v,w=s[x][i].w;
		if(y==fa) continue;
		d1[y]=d1[x]+w;
		if(black[y]&&d1[y]>max1) {
			max1=d1[y];
			id1=y;
		}
		dfs1(y,x);
	}
}
int dep[N],f[N],dis[N];
void dfs2(int x,int fa){
	f[x]=fa;
	dep[x]=dep[fa]+1;
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].v,w=s[x][i].w;
		if(y==fa) continue;
		d2[y]=d2[x]+w;
		if(black[y]&&d2[y]>max2) {
			max2=d2[y];
			id2=y;
		}
		dfs2(y,x);
	}
}
int siz[N],dp1[N],dp2[N],siz2[N];
void dfs3(int x,int fa){
	if(black[x]) siz[x]=1;
	if(siz[x])
	 dp1[x]=dis[x];
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].v,w=s[x][i].w;
		if(y==fa) continue;
		dis[y]=dis[x]+w;
		dfs3(y,x);
		siz[x]+=siz[y];
		if(siz[x]) dp1[x]=max(dp1[x],dp1[y]);
	}
} int rt[N];
void dfs4(int x,int fa,int root){
	rt[x]=root;
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].v;
		if(y==fa) continue;
		dfs4(y,x,root);
	}
} 
vector<node>ss;
void dfs5(int x,int sum){
	ss.push_back(node{x,sum});
	if(sum>=(max2+1)/2) return ;
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].v,w=s[x][i].w;
		if(y!=f[x]) continue ;dfs5(y,sum+w);
		return ;		
	}
}
int main(){
	n=read(),m=read();
	for(int i=1;i<=m;i++) {
		int x=read();
		black[x]=1;
	}
	for(int i=1;i<n;i++) {
		int u=read(),v=read(),w=read();
		s[u].push_back(node{v,w});
		s[v].push_back(node{u,w});
	}
	dfs1(1,0);
	dfs2(id1,0);
	dfs5(id2,0);
	int zhong=0;
	int xx=(max2+1)/2;
	for(int i=0;i<ss.size();i++) {
		if(ss[i].w<=xx&&ss[i+1].w>=xx) {
			int d1=xx-ss[i].w,d2=ss[i+1].w-xx;
			if(d1<d2) zhong=ss[i].v;
			else zhong=ss[i+1].v;
		}
	}
	dfs3(zhong,0);
	int cnt=0,dsiz=0; 
	rt[zhong]=zhong;
	for(int i=0;i<s[zhong].size();i++) {
		int y=s[zhong][i].v;
		dfs4(y,zhong,y);
		if(dp1[y]==dp1[zhong]) {
			cnt++;
			dsiz+=siz[y];
		}
	}
	int ans=0,res=0;
	for(int i=1;i<=n;i++) {
		if(black[i]) continue;
		int sum=0;
		sum+=siz[i];
		if(i!=zhong){
			if(dp1[zhong]==dp1[i]&&cnt==1)
				sum+=(siz[zhong]-siz[rt[i]]); //一条最大链，在最大链上 
			else if(cnt==1&&dp1[i]+dp1[zhong]==max2)
				sum+=(dsiz); //一条最大链，在次大链上 
			else if(cnt==2&&dp1[i]==dp1[zhong]) sum+=(dsiz-siz[rt[i]]); // 2条最大链，在最大链 
		}
		if(sum>ans) {
			ans=sum;
			res=1;
		}else if(sum==ans) {
			res++;
		}
	}
	cout<<ans<<" "<<res;
	return 0;
}

