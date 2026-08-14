#include <bits/stdc++.h>
#define int long long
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
const int N=2e5+500;
vector<pii>s[N];
int w[N],dep[N],mx[N],son[N],lf[N];
void dfs(int x,int fa) {
	dep[x]=dep[fa]+w[x];mx[x]=dep[x];
	int maxson=-1;
	for(auto t:s[x]) {
		int y=t.fi,_w=t.se;
		if(y==fa) continue;	
		w[y]=_w;
		dfs(y,x);
		if(mx[y]>maxson) {
			son[x]=y;maxson=mx[y];
		}
		mx[x]=max(mx[x],mx[y]);
	}
	if(s[x].size()==1&&x!=1) lf[x]=1;
} 
int wl[N];
void dfs2(int x,int fa,int top) {
	if(!son[x]) return ;
	wl[son[x]]=wl[x]+w[son[x]];
	dfs2(son[x],x,top);
	for(auto t:s[x]) {
		int y=t.fi;
		if(y==fa||y==son[x]) continue;
		wl[y]=w[y],dfs2(y,x,y);		
	}
} 
signed main(){
//	fil();
	int n=read();
//	for(int i=1;i<=n;i++) w[i]=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read(),w=read();s[v].push_back(pii(u,w));s[u].push_back(pii(v,w));
	}
	dfs(1,0);dfs2(1,0,1);
	for(int i=1;i<=n;i++) if(!lf[i]) wl[i]=0;
	sort(wl+1,wl+1+n,[](int x,int y){
		return x>y;
	});
	int sum=0;
	for(int i=1;i<=n;i++) {
		sum+=wl[i]*2;
		cout<<sum<<"\n";
	}
//	cout<<sum<<endl;
	return 0;
}

