#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
inline int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("game2.in","r",stdin);
//	freopen("game.out","w",stdout);
}
#define db if(0)
const int N=5e5+500;
int vis[N],_f1[N],a[N]; 
struct node{
	int v,w;
};
vector<node>s[N]; 
vector<node>g[N];
int ru[N],ru2[N],chu[N],chu2[N],_f2[N];
int f[N],siz[N];
int find(int x) {
	if(f[x]==x) return x;
	return f[x]=find(f[x]);
}
void merge(int x,int y) {
	if(x==y) return ;
	if(siz[x]<siz[y]) swap(x,y);
	siz[x]+=siz[y],f[y]=x; 
}
queue<int>q1,q2;
stack<int>st;
int tag[N];
void dfs(int x) {
	if(ru[x]) return ;
	tag[x]=1;
	st.push(x); 
	for(int i=0;i<g[x].size();i++) {
		int v=g[x][i].v,w=g[x][i].w;
		if(a[v]) continue;
		if(w!=0) continue;
		if(tag[v]) {
			while(!st.empty()) {
				int t=st.top();st.pop();
				cout<<t<<endl;
				a[t]=3;
				if(t==v) break;
			}			
		}else {
			dfs(v); 
		}
			
	}
	if(!a[x]) st.pop();
}
void dfs2(int x) {
	if(chu[x]) return ;
	tag[x]=1;
	st.push(x); 
	for(int i=0;i<s[x].size();i++) {
		int v=s[x][i].v,w=s[x][i].w;
		if(a[v]) continue;
		if(w!=0) continue;
		if(tag[v]) {
			while(!st.empty()) {
				int t=st.top();st.pop();
				cout<<t<<endl;
				a[t]=4;
				if(t==v) break;
			}			
		}else {
			dfs2(v); 
		}
			
	}
	if(!a[x]) st.pop();
}
int main() {
	fil();
	int n=read(),m=read();
	for(int i=1;i<=m;i++) {
		int u=read(),v=read(),w=read();
		if(w==1) s[u].push_back(node{v,w}),g[v].push_back(node{u,w}),ru[v]++,chu[u]++;
		if(w==0) s[v].push_back(node{u,w}),g[u].push_back(node{v,w}),ru2[u]++,chu2[v]++;
	}
	//no H-
	for(int i=1;i<=n;i++) {
		if(ru[i]==0&&ru2[i]==0) {
			a[i]=3;	
			q1.push(i);
		} 
	}
	while(!q1.empty()) {
		int x=q1.front();q1.pop();
		for(int i=0;i<s[x].size();i++) {
			int y=s[x][i].v,w=s[x][i].w;
			if(w!=0) continue;
			if(w==0) {
				ru2[y]--;
				if(ru[y]==0&&ru2[y]==0) a[y]=3,q1.push(y);
			}
		}
	}
	for(int i=1;i<=n;i++) {
		if(chu[i]==0&&chu2[i]==0) {
			q2.push(i);
			a[i]=4;
		} 
	}
	for(int i=1;i<=n;i++) {
		if(!a[i]) {
			if(!tag[i]) dfs(i);
		}
	}
	memset(tag,0,sizeof tag);
	for(int i=1;i<=n;i++) {
		if(!a[i]) {
			if(!tag[i]) dfs2(i);
		}
	}
	while(!q2.empty()) {
		int x=q2.front();q2.pop();
		for(int i=0;i<g[x].size();i++) {
			int y=g[x][i].v,w=g[x][i].w;
			if(w!=0) continue;
			if(w==0) {
				chu2[y]--;
				if(chu[y]==0&&chu2[y]==0) a[y]=4,q2.push(y);
			}
		}
	}
	for(int i=1;i<=n;i++) cout<<a[i];
	cout<<endl;
	/*find 2,3*/
	for(int i=1;i<=2*n;i++) f[i]=i,siz[i]=1;
	for(int i=1;i<=n;i++) {
		if(a[i]) continue;
		for(int j=0;j<s[i].size();j++) {
			int y=s[i][j].v,w=s[i][j].w;
			if(a[y]) continue;
			if(w==0) {
				//same
//				 cout<<i<<"="<<y<<endl;
				int u=find(i),v=find(y);
				int uu=find(i+n),vv=find(y+n);
				merge(u,v);
				merge(uu,vv);
			}else {
				//diff
//				 cout<<i<<"ne"<<y<<endl;
				int u=find(i),v=find(y);
				int uu=find(i+n),vv=find(y+n);
				merge(u,vv);
				merge(uu,v);
			}
		}
	}
	
	for(int i=1;i<=n;i++) {
		if(a[i]) continue;
		if(find(i)==find(i+n)) {
			cout<<"NO\n";
			return 0;
		} 
	}
	puts("YES");
	int cnt=0;
	for(int i=1;i<=2*n;i++) {
		if(a[i]) continue;
		if(i>n&&a[i-n]) continue;
		if(f[i]==i) {
			a[i]=(cnt%2);
			cnt++;
		}
	}
	for(int i=1;i<=n;i++) if(!a[i]) a[i]=a[find(i)];
	for(int i=1;i<=n;i++) {
		if(a[i]==3) cout<<"C";
		if(a[i]==1) cout<<"A";
		if(a[i]==0) cout<<"B";
		if(a[i]==4) cout<<"D";
	}
	cout<<endl;
	return 0;
}
/*
4 5
1 2 1
3 1 0
2 3 0
4 3 0
4 2 1
*/
