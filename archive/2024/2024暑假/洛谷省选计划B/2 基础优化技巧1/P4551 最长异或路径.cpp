#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
struct node{
	int v,w;
};
const int N=1e5+505;
vector<node>s[N];
int a[N];
void dfs(int x,int fa) {
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].v,w=s[x][i].w;
		if(y==fa) continue;
		a[y]=a[x]^w;
		dfs(y,x);
	}
}
struct trie{
	int ch[N*32][2],cnt=1,siz[N*32];
	void insert(int num) {
		int x=1;
		for(int i=30;~i;i--) {
			siz[x]++;
			if(num&(1<<i)) {
				if(!ch[x][1]) ch[x][1]=++cnt;
				x=ch[x][1];
			}else{
				if(!ch[x][0]) ch[x][0]=++cnt;
				x=ch[x][0];
			}
		}
		siz[x]++;
	}
	int query(int num) {
		int x=1,ans=0;
		for(int i=30;~i;i--) {
			if(num&(1<<i)) {
				if(ch[x][0]) x=ch[x][0],ans+=(1<<i);
				else x=ch[x][1];
			}else{
				if(ch[x][1]) x=ch[x][1],ans+=(1<<i);
				else x=ch[x][0];
			}
		}
		return ans;
	} 
}t;
int main(){
	//fil();
	int n=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read(),w=read();
		s[u].push_back(node{v,w});
		s[v].push_back(node{u,w});
	}
	dfs(1,0);
	for(int i=1;i<=n;i++) {
		t.insert(a[i]);
	}
	int ans=0;
	for(int i=1;i<=n;i++) {
		ans=max(ans,t.query(a[i]));
	}
	cout<<ans<<endl;
	return 0;
}

